#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QString>
#include <QVariant>
#include <QList>
#include <QDateTime>
#include <QObject>


struct DBMessage {
    int id;
    QString text;
    QString sender;
    QString recipient;
    qint64 timestamp; // Время (unix timestamp)
    bool isOutgoing; // Исходящее ли?
    int status; // 0 - отправлено, 1 - прочитано
};

class DatabaseManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QStringList chatPartners READ getChatPartnersList NOTIFY chatPartnersChanged)
public:
    explicit DatabaseManager(QObject *parent = nullptr) : QObject(parent) {}
    static bool initialize(const QString &dbPath = "client.db");
    static bool createTables();
    int saveMessage(const QString &text, const QString &sender, const QString &recipient, int status, qint64 time);
    static QList<DBMessage> getHistory();
    static bool updateMessageStatus(int msgId, int newStatus);
    Q_INVOKABLE static bool deleteMessagesBySender(const QString &senderName);
    QStringList getChatPartnersList() {
        return m_chatPartners;
    }
    Q_INVOKABLE void updatePartners();
    QList<DBMessage> getMessagesForContact(const QString &username);
    static QList<DBMessage> getHistoryForContact(const QString &contactName);
    Q_INVOKABLE bool createChat(const QString &partnerName);
    static int getChatIdByPartner(const QString &partnerName);
    bool deleteChat(const QString &partnerName);

signals:
    void chatPartnersChanged();

private:
    QStringList m_chatPartners;
    //DatabaseManager() = default;
};

#endif // DATABASEMANAGER_H
