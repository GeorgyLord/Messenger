#include "databasemanager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

bool DatabaseManager::initialize(const QString &dbPath)
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(dbPath);
    if (!db.open()) {
        qDebug() << "Не удалось открыть базу данных:" << db.lastError().text();
        return false;
    }
    return createTables();
}

bool DatabaseManager::createTables()
{
    QSqlQuery query;

    if (!query.exec("CREATE TABLE IF NOT EXISTS user ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                    "username TEXT NOT NULL UNIQUE)")) {
        qDebug() << "Ошибка создания таблицы user:" << query.lastError().text();
        return false;
    }

    if (!query.exec("CREATE TABLE IF NOT EXISTS message ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                    "user_id INTEGER NOT NULL, "
                    "flag INTEGER NOT NULL, "
                    "time INTEGER NOT NULL, "
                    "FOREIGN KEY(user_id) REFERENCES user(id))")) {
        qDebug() << "Ошибка создания таблицы message:" << query.lastError().text();
        return false;
    }

    query.exec("CREATE INDEX IF NOT EXISTS idx_message_user_id ON message(user_id)");

    return true;
}

int DatabaseManager::addUser(const QString &username)
{
    QSqlQuery query;
    query.prepare("INSERT INTO user (username) VALUES (:username)");
    query.bindValue(":username", username);
    if (!query.exec()) {
        qDebug() << "Ошибка добавления пользователя:" << query.lastError().text();
        return -1;
    }
    return query.lastInsertId().toInt();
}

QList<User> DatabaseManager::getAllUsers()
{
    QList<User> users;
    QSqlQuery query("SELECT id, username FROM user ORDER BY username");
    while (query.next()) {
        User u;
        u.id = query.value(0).toInt();
        u.username = query.value(1).toString();
        users.append(u);
    }
    return users;
}

bool DatabaseManager::removeUser(int userId)
{
    removeMessagesForUser(userId);
    QSqlQuery query;
    query.prepare("DELETE FROM user WHERE id = :id");
    query.bindValue(":id", userId);
    return query.exec();
}

int DatabaseManager::addMessage(int userId, int flag, qint64 time)
{
    QSqlQuery query;
    query.prepare("INSERT INTO message (user_id, flag, time) VALUES (:user_id, :flag, :time)");
    query.bindValue(":user_id", userId);
    query.bindValue(":flag", flag);
    query.bindValue(":time", time);
    if (!query.exec()) {
        qDebug() << "Ошибка добавления сообщения:" << query.lastError().text();
        return -1;
    }
    return query.lastInsertId().toInt();
}

QList<Message> DatabaseManager::getMessagesForUser(int userId)
{
    QList<Message> messages;
    QSqlQuery query;
    query.prepare("SELECT id, user_id, flag, time FROM message WHERE user_id = :user_id");
    query.bindValue(":user_id", userId);
    if (query.exec()) {
        while (query.next()) {
            Message m;
            m.id = query.value(0).toInt();
            m.userId = query.value(1).toInt();
            m.flag = query.value(2).toInt();
            m.time = query.value(3).toLongLong();
            messages.append(m);
        }
    }
    return messages;
}

bool DatabaseManager::removeMessagesForUser(int userId)
{
    QSqlQuery query;
    query.prepare("DELETE FROM message WHERE user_id = :user_id");
    query.bindValue(":user_id", userId);
    return query.exec();
}
