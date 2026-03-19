#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QString>
#include <QVariant>
#include <QList>

struct User {
    int id;
    QString username;
};

struct Message {
    int id;
    int userId;
    int flag;
    qint64 time;
};

class DatabaseManager
{
public:
    static bool initialize(const QString &dbPath = "client.db");

    static bool createTables();

    static int addUser(const QString &username);
    static QList<User> getAllUsers();
    static bool removeUser(int userId);

    static int addMessage(int userId, int flag, qint64 time);
    static QList<Message> getMessagesForUser(int userId);
    static bool removeMessagesForUser(int userId);

private:
    DatabaseManager() = default;
};

#endif // DATABASEMANAGER_H
