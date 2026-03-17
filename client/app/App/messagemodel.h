#ifndef MESSAGEMODEL_H
#define MESSAGEMODEL_H

#include <QDateTime>
#include <QList>
#include <QAbstractListModel>


struct Message {
    QString text;
    QString sender;
    QDateTime timestamp;
    bool isOutgoing;
    bool isDelivered;
    bool isRead;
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
        IsDeliveredRole,
        IsReadRole
    };

    explicit MessageModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE void addMessage(const QString &text, const QString &sender, bool isOutgoing);
    Q_INVOKABLE void addReceivedMessage(const QString &text, const QString &sender);
    Q_INVOKABLE void addSentMessage(const QString &text, const QString &recipient);
    Q_INVOKABLE void clear();
    Q_INVOKABLE void markAsDelivered(int index);
    Q_INVOKABLE void markAsRead(int index);
    Q_INVOKABLE Message getMessage(int index) const;

signals:
    // думаю сделать прокрутку вниз при новом сообщении
    void countChanged();
    void newMessageAdded(int index);

private:
    QList<Message> m_messages;

    QString formatTime(const QDateTime &time) const;
    void appendMessage(const Message &message);
};

#endif // MESSAGEMODEL_H
