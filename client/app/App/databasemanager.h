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
    int id_local;
    int id_server;
    QString text;
    QString sender;
    QString recipient;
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
    static DatabaseManager* instance();

    //explicit DatabaseManager(QObject *parent = nullptr) : QObject(parent) {}
    explicit DatabaseManager(QObject *parent = nullptr);
    bool initialize(const QString &dbPath = "client.db");
    bool createTables();


    //int saveMessage(const QString &text, const int &id_sender, const int &id_recipient, int status, qint64 time);
    int saveMessage(int id, int id_chat, const QString &text, const QString &sender, const QString &recipient, int status, qint64 timestamp);
    Q_INVOKABLE int qsaveMessage(int id, int id_chat, const QString &text, const QString &sender, const QString &recipient, int status, qint64 timestamp){
        return saveMessage(id, id_chat, text,sender, recipient, status, timestamp);
    }

    QList<DBMessage> getHistory();
    bool updateMessageStatus(int msgId, int newStatus);
    Q_INVOKABLE static bool deleteMessagesBySender(const QString &senderName);
    QStringList getChatPartnersList() {
        return m_chatPartners;
    }
    Q_INVOKABLE void updatePartners();
    QList<DBMessage> getMessagesForContact(const QString &username);
    QList<DBMessage> getHistoryForContact(const QString &contactName);
    int createChat(const QString &partner);
    Q_INVOKABLE int qcreateChat(const QString &partner){
        return createChat(partner);
    }
    int getChatIdByPartner(int &id_partnerName);
    int getChatIdByPartners(int userId1, int userId2);
    Q_INVOKABLE bool deleteChat(const QString &partnerName);
    Q_INVOKABLE QString getUsernameById(int userId);
    Q_INVOKABLE int getUserIdByUsername(const QString &username);
    //int addUser(const QString &username);
    static bool addUser(int userId, const QString &username, const QString description, int isOnline, int last_seen);
    Q_INVOKABLE bool qaddUser(int userId, const QString &username, const QString description, int isOnline, int last_seen){
        return addUser(userId, username, description, isOnline, last_seen);
    }
    void set_networkManager(NetworkManager* nm);
    QList<DBMessage> getMessagesByChatId(int chatId);
    bool userExists(const QString &username);
    bool userExists(int userId);
    int getChatIdByUsernames(const QString &user1, const QString &user2);
    Q_INVOKABLE int getChatId(const QString &u1, const QString &u2) {
        return getChatIdByUsernames(u1, u2);
    }
    bool assignServerId(int serverId, int newStatus);

signals:
    void chatPartnersChanged();

private:
    QStringList m_chatPartners;
    NetworkManager* m_networkManager = nullptr;
    //DatabaseManager() = default;
    static DatabaseManager* m_instance;
};

#endif // DATABASEMANAGER_H
