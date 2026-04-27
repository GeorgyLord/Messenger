#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QString>
#include <QVariant>
#include <QList>
#include <QDateTime>
#include <QObject>


class NetworkManager;


struct DBMessage {
    int id;
    QString text;
    int id_sender;
    int id_recipient;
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
    int saveMessage(const QString &text, const int &id_sender, const int &id_recipient, int status, qint64 time);
    static QList<DBMessage> getHistory();
    static bool updateMessageStatus(int msgId, int newStatus);
    Q_INVOKABLE static bool deleteMessagesBySender(const QString &senderName);
    QStringList getChatPartnersList() {
        return m_chatPartners;
    }
    Q_INVOKABLE void updatePartners();
    QList<DBMessage> getMessagesForContact(const QString &username);
    static QList<DBMessage> getHistoryForContact(const QString &contactName);
    Q_INVOKABLE bool createChat(const int &id_partner);
    int getChatIdByPartner(int &id_partnerName);
    int getChatIdByPartners(int userId1, int userId2);
    bool deleteChat(const QString &partnerName);
    Q_INVOKABLE QString getUsernameById(int userId);
    Q_INVOKABLE int getUserIdByUsername(const QString &username);
    int addUser(const QString &username);
    int addUser(const QString &username, bool isOnline);
    void set_networkManager(NetworkManager* nm);
    QList<DBMessage> getMessagesByChatId(int chatId);
    bool userExists(const QString &username);
    bool userExists(int userId);

signals:
    void chatPartnersChanged();

private:
    QStringList m_chatPartners;
    NetworkManager* m_networkManager = nullptr;
    //DatabaseManager() = default;
};

#endif // DATABASEMANAGER_H
