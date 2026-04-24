#include "messagemodel.h"
#include "databasemanager.h" // Подключаем менеджер БД
#include <QDebug>
#include <QSqlQuery>

MessageModel::MessageModel(DatabaseManager *db, QObject *parent)
    : QAbstractListModel(parent), m_db(db)
{
    // loadHistory();
    m_activeContact = "";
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
        return (message.sender == "Me");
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

void MessageModel::addMessage(const QString &text, const QString &sender, const QString &recipient)
{
    qint64 currentTime = QDateTime::currentSecsSinceEpoch();
    int initialStatus = (sender == "Me") ? StatusSending : StatusRead;
    int dbId = m_db->saveMessage(text, sender, recipient, initialStatus, currentTime);
    bool isRelevant = (sender == m_activeContact && recipient == "Me") ||
                      (sender == "Me" && recipient == m_activeContact);

    if (isRelevant) {
        Message msg;
        msg.dbId = dbId;
        msg.text = text;
        msg.sender = sender;
        msg.timestamp = QDateTime::fromSecsSinceEpoch(currentTime);
        msg.status = initialStatus;
        appendMessage(msg);
    }
}

void MessageModel::addReceivedMessage(const QString &text, const QString &sender)
{
    addMessage(text, sender, "Me");
}

void MessageModel::addSentMessage(const QString &text, const QString &recipient)
{
    addMessage(text, "Me", recipient);
}

void MessageModel::loadHistory()
{
    beginResetModel();
    m_messages.clear();

    QList<DBMessage> dbHistory = m_db->getHistory();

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

        m_db->updateMessageStatus(m_messages[index].dbId, status);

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

    int chatId = DatabaseManager::getChatIdByPartner(contactName);

    beginResetModel();
    m_messages.clear();
    if (chatId != -1) {
        QSqlQuery query;
        query.prepare("SELECT id, text, sender, recipient, timestamp, status FROM local_messages "
                      "WHERE id_chat = :id ORDER BY timestamp ASC");
        query.bindValue(":id", chatId);

        if (query.exec()) {
            while (query.next()) {
                Message msg;
                msg.dbId = query.value(0).toInt();
                msg.text = query.value(1).toString();
                msg.sender = query.value(2).toString();
                msg.timestamp = QDateTime::fromSecsSinceEpoch(query.value(4).toLongLong());
                msg.status = query.value(5).toInt();
                m_messages.append(msg);
            }
        }
    }

    endResetModel();
    emit countChanged();
    qDebug() << "[MM] Обнокление списка сообщений";
}
