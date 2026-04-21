#include "messagemodel.h"
#include "databasemanager.h" // Подключаем менеджер БД
#include <QDebug>

MessageModel::MessageModel(QObject *parent)
    : QAbstractListModel(parent)
{
    loadHistory();
}

int MessageModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return m_messages.size();
}

QVariant MessageModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_messages.size())
        return QVariant();

    const Message &message = m_messages.at(index.row());

    switch (role) {
    case TextRole:
        return message.text;
    case SenderRole:
        return message.sender;
    case TimestampRole:
        return message.timestamp;
    case TimeStringRole:
        return formatTime(message.timestamp);
    case IsOutgoingRole:
        return message.isOutgoing;
    case StatusRole:
        return message.status;
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> MessageModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[TextRole] = "text";
    roles[SenderRole] = "sender";
    roles[TimestampRole] = "timestamp";
    roles[TimeStringRole] = "timeString";
    roles[IsOutgoingRole] = "isOutgoing";
    roles[StatusRole] = "status";
    return roles;
}

void MessageModel::addMessage(const QString &text, const QString &sender, const QString &recipient, bool isOutgoing)
{
    qint64 currentTime = QDateTime::currentSecsSinceEpoch();
    int initialStatus = isOutgoing ? StatusSending : StatusRead;
    int dbId = DatabaseManager::saveMessage(text, sender, recipient, isOutgoing, initialStatus, currentTime);
    bool isRelevant = (isOutgoing && recipient == m_activeContact) || (!isOutgoing && sender == m_activeContact);

    if (isRelevant) {
        Message msg;
        msg.dbId = dbId;
        msg.text = text;
        msg.sender = sender;
        msg.timestamp = QDateTime::fromSecsSinceEpoch(currentTime);
        msg.isOutgoing = isOutgoing;
        msg.status = initialStatus;
        appendMessage(msg);
    }
}

void MessageModel::addReceivedMessage(const QString &text, const QString &sender)
{
    addMessage(text, sender, "Me", false);
}

void MessageModel::addSentMessage(const QString &text, const QString &recipient)
{
    addMessage(text, "Me", recipient, true);
}

void MessageModel::loadHistory()
{
    beginResetModel();
    m_messages.clear();

    QList<DBMessage> dbHistory = DatabaseManager::getHistory();

    for(const DBMessage &dbMsg : dbHistory) {
        Message msg;
        msg.dbId = dbMsg.id;
        msg.text = dbMsg.text;
        msg.sender = dbMsg.sender;
        msg.timestamp = QDateTime::fromSecsSinceEpoch(dbMsg.timestamp);
        msg.isOutgoing = dbMsg.isOutgoing;
        msg.status = dbMsg.status;
        m_messages.append(msg);
    }

    endResetModel();
    emit countChanged();
}

void MessageModel::setStatus(int index, int status)
{
    if (index >= 0 && index < m_messages.size()) {
        m_messages[index].status = status;

        DatabaseManager::updateMessageStatus(m_messages[index].dbId, status);

        emit dataChanged(this->index(index), this->index(index), {StatusRole});
    }
}

void MessageModel::clear()
{
    if (!m_messages.isEmpty()) {
        beginRemoveRows(QModelIndex(), 0, m_messages.size() - 1);
        m_messages.clear();
        endRemoveRows();

        //DatabaseManager::deleteMessagesBySender();

        emit countChanged();
    }
}

QString MessageModel::formatTime(const QDateTime &time) const
{
    return time.toString("hh:mm");
}

void MessageModel::appendMessage(Message &message)
{
    beginInsertRows(QModelIndex(), m_messages.size(), m_messages.size());
    m_messages.append(message);
    endInsertRows();
    emit countChanged();
    emit newMessageAdded(m_messages.size() - 1);
}


void MessageModel::loadMessagesForContact(const QString &contactName)
{
    m_activeContact = contactName;

    beginResetModel();
    m_messages.clear();

    QList<DBMessage> dbHistory = DatabaseManager::getHistoryForContact(contactName);

    for(const DBMessage &dbMsg : dbHistory) {
        Message msg;
        msg.dbId = dbMsg.id;
        msg.text = dbMsg.text;
        msg.sender = dbMsg.sender;
        msg.timestamp = QDateTime::fromSecsSinceEpoch(dbMsg.timestamp);
        msg.isOutgoing = dbMsg.isOutgoing;
        msg.status = dbMsg.status;
        m_messages.append(msg);
    }

    endResetModel();
    emit countChanged();
    qDebug() << "[MM] Обнокление списка сообщений";
}
