#include "messagemodel.h"
#include "databasemanager.h"
#include <QDebug>
#include <QSqlQuery>
#include <networkmanager.h>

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
    case StatusRole:
        return message.status;
    case IsFileRole:
        return message.is_file;
    case FilePathRole:
        return message.file_path;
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
    roles[StatusRole] = "status";
    roles[IsFileRole] = "isFile";
    roles[FilePathRole] = "filePath";
    return roles;
}

void MessageModel::addMessage(const QString &text, const int id_sender, const int &id_recipient)
{
    //int id_sender = m_networkManager->getCurrentUserId();
    qint64 currentTime = QDateTime::currentSecsSinceEpoch();

    // if (id_sender != id_recipient) {
    //     int dbId = m_db->saveMessage(text, id_sender, id_recipient, 0, currentTime);
    //     Message msg;
    //     msg.id = dbId;
    //     msg.text = text;
    //     msg.id_sender = id_sender;
    //     msg.timestamp = QDateTime::fromSecsSinceEpoch(currentTime);
    //     msg.status = 0;
    //     appendMessage(msg);
    // }
}

// void MessageModel::addReceivedMessage(const Message message)
// {

// }

void MessageModel::addReceivedMessage(const QString &text, const int &id_sender)
{
    //qDebug() << id_sender << "отправляет" << m_networkManager->getCurrentUserId() << text;
    //m_db->addUser(id_sender);
    addMessage(text, id_sender, m_networkManager->getCurrentUserId());
}

void MessageModel::addSentMessage(const QString &text, const int &id_recipient)
{
    //qDebug() << m_networkManager->getCurrentUserId() << "отправляет" << id_recipient << text;
    addMessage(text, m_networkManager->getCurrentUserId(), id_recipient);
}

void MessageModel::loadHistory()
{
    beginResetModel();
    m_messages.clear();

    QList<DBMessage> dbHistory = m_db->getHistory();

    for(const DBMessage &dbMsg : dbHistory) {
        Message msg;
        msg.id = dbMsg.id_server;
        msg.text = dbMsg.text;
        msg.sender = dbMsg.sender;
        msg.timestamp = QDateTime::fromSecsSinceEpoch(dbMsg.timestamp);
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

        m_db->updateMessageStatus(m_messages[index].id, status);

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


void MessageModel::loadMessagesForContact(const QString &contactName) {
    beginResetModel(); // Сообщаем QML, что модель сейчас полностью изменится

    m_messages.clear();
    QList<DBMessage> history = m_db->getMessagesForContact(contactName);

    for (const DBMessage &dbMsg : history) {
        Message msg;
        msg.id = dbMsg.id_server;
        msg.text = dbMsg.text;
        msg.sender = dbMsg.sender;
        msg.timestamp = QDateTime::fromSecsSinceEpoch(dbMsg.timestamp);
        msg.status = dbMsg.status;
        msg.is_file = dbMsg.isFile;
        msg.file_path = dbMsg.filePath;
        m_messages.append(msg);
        //qDebug() << "-----------";
        //qDebug() << msg.file_path;
    }
    endResetModel(); // Сообщаем QML, что можно перерисовывать список
    emit countChanged();
}


void MessageModel::set_networkManager(NetworkManager* nm){
    m_networkManager = nm;
    qDebug() << "[MessageModel] NetworkManager установлен";
}
