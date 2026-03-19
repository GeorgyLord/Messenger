#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QString>
#include <QVariant>
#include <QList>
#include <QDateTime>

struct DBMessage {
    int id;
    QString text;
    QString sender;
    qint64 timestamp; // Время (unix timestamp)
    bool isOutgoing; // Исходящее ли?
    int status; // 0 - отправляется, 1 - отправлено, 2 - доставлено, 3 - прочитано
};

class DatabaseManager
{
public:
    static bool initialize(const QString &dbPath = "client.db");
    static bool createTables();
    static int saveMessage(const QString &text, const QString &sender, bool isOutgoing, int status, qint64 time);
    static QList<DBMessage> getHistory();
    static bool updateMessageStatus(int msgId, int newStatus);

private:
    DatabaseManager() = default;
};

#endif // DATABASEMANAGER_H
