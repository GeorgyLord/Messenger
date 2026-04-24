#ifndef MESSAGEMODEL_H
#define MESSAGEMODEL_H

#include <QDateTime>
#include <QList>
#include <QAbstractListModel>
#include "databasemanager.h"

struct Message {
    int dbId;
    QString text;
    QString sender;
    QDateTime timestamp;
    bool isOutgoing;
    int status; // 0=Sending, 1=Read
    Message() = default;
    Message(int id, QString sender, QString text, QDateTime time, bool isOutgoing, int status): dbId(id), text(text),
        sender(sender), timestamp(time), isOutgoing(isOutgoing), status(status) {}


};

class MessageModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ rowCount NOTIFY countChanged)

public:
    enum Roles {
        TextRole = Qt::UserRole + 1,
        SenderRole,
        TimestampRole,
        TimeStringRole,
        IsOutgoingRole,
        StatusRole
    };

    enum MessageStatus {
        StatusSending = 0,
        StatusRead = 1
    };
    Q_ENUM(MessageStatus)

    explicit MessageModel(DatabaseManager *db, QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE void addMessage(const QString &text, const QString &sender, const QString &recipient);
    Q_INVOKABLE void addReceivedMessage(const QString &text, const QString &sender);
    Q_INVOKABLE void addSentMessage(const QString &text, const QString &recipient);

    Q_INVOKABLE void clear();

    Q_INVOKABLE void loadHistory();

    Q_INVOKABLE void setStatus(int index, int status);

    Q_INVOKABLE void loadMessagesForContact(const QString &contactName);
signals:
    void countChanged();
    void newMessageAdded(int index);

private:
    DatabaseManager *m_db;
    QList<Message> m_messages;

    QString formatTime(const QDateTime &time) const;
    void appendMessage(Message &message);

    QString m_activeContact;
};

Q_DECLARE_METATYPE(Message)
Q_DECLARE_METATYPE(QSharedPointer<Message>)

#endif // MESSAGEMODEL_H
