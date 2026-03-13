#include "MessageModel.h"
#include <QDebug>

MessageModel::MessageModel(QObject *parent)
    : QAbstractListModel(parent)
{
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
    case IsDeliveredRole:
        return message.isDelivered;
    case IsReadRole:
        return message.isRead;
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
    roles[IsDeliveredRole] = "isDelivered";
    roles[IsReadRole] = "isRead";
    return roles;
}

void MessageModel::addMessage(const QString &text, const QString &sender, bool isOutgoing)
{
    Message msg;
    msg.text = text;
    msg.sender = sender;
    msg.timestamp = QDateTime::currentDateTime();
    msg.isOutgoing = isOutgoing;
    msg.isDelivered = false;
    msg.isRead = false;

    appendMessage(msg);
}

void MessageModel::addReceivedMessage(const QString &text, const QString &sender)
{
    addMessage(text, sender, false);
}

void MessageModel::addSentMessage(const QString &text, const QString &recipient)
{
    addMessage(text, recipient, true);
}

void MessageModel::clear()
{
    if (!m_messages.isEmpty()) {
        beginRemoveRows(QModelIndex(), 0, m_messages.size() - 1);
        m_messages.clear();
        endRemoveRows();
        emit countChanged();
    }
}

void MessageModel::markAsDelivered(int index)
{
    if (index >= 0 && index < m_messages.size()) {
        m_messages[index].isDelivered = true;
        emit dataChanged(this->index(index), this->index(index), {IsDeliveredRole});
    }
}

void MessageModel::markAsRead(int index)
{
    if (index >= 0 && index < m_messages.size()) {
        m_messages[index].isRead = true;
        emit dataChanged(this->index(index), this->index(index), {IsReadRole});
    }
}

Message MessageModel::getMessage(int index) const
{
    if (index >= 0 && index < m_messages.size()) {
        return m_messages.at(index);
    }
    return Message();
}

QString MessageModel::formatTime(const QDateTime &time) const
{
    return time.toString("hh:mm");
}

void MessageModel::appendMessage(const Message &message)
{
    beginInsertRows(QModelIndex(), m_messages.size(), m_messages.size());
    m_messages.append(message);
    endInsertRows();
    emit countChanged();
    emit newMessageAdded(m_messages.size() - 1);
}
