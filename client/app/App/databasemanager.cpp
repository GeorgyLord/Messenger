#include "databasemanager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QStandardPaths>
#include <QDir>
#include <QFileInfo> // для вывода абсолютного пути

bool DatabaseManager::initialize(const QString &dbPath)
{
    QString path = dbPath;

    QFileInfo checkFile(path);
    qDebug() << "[DB] Попытка инициализации БД по пути:" << checkFile.absoluteFilePath();

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(path);

    if (!db.open()) {
        qDebug() << "DatabaseManager: Не удалось открыть базу данных:" << db.lastError().text();
        return false;
    }
    qDebug() << "DatabaseManager: База данных открыта:" << path;
    return createTables();
}

bool DatabaseManager::createTables()
{
    qDebug() << "[DB] Проверка/создание таблиц...";

    QSqlQuery query;

    // status: 0=Sending, 1=Sent, 2=Delivered, 3=Read
    QString createMsgTable = R"(
        CREATE TABLE IF NOT EXISTS local_messages (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            text TEXT,
            sender TEXT,
            timestamp INTEGER,
            is_outgoing INTEGER,
            status INTEGER
        )
    )";

    if (!query.exec(createMsgTable)) {
        qDebug() << "DatabaseManager: Ошибка создания таблицы local_messages:" << query.lastError().text();
        return false;
    }

    return true;
}

int DatabaseManager::saveMessage(const QString &text, const QString &sender, bool isOutgoing, int status, qint64 time)
{
    qDebug() << "[DB] Сохранение сообщения от" << sender << ":" << text;

    QSqlQuery query;
    query.prepare("INSERT INTO local_messages (text, sender, timestamp, is_outgoing, status) "
                  "VALUES (:text, :sender, :time, :is_outgoing, :status)");

    query.bindValue(":text", text);
    query.bindValue(":sender", sender);
    query.bindValue(":time", time);
    query.bindValue(":is_outgoing", isOutgoing ? 1 : 0);
    query.bindValue(":status", status);

    if (!query.exec()) {
        qDebug() << "DatabaseManager: Ошибка сохранения сообщения:" << query.lastError().text();
        return -1;
    }
    return query.lastInsertId().toInt();
}

QList<DBMessage> DatabaseManager::getHistory()
{
    qDebug() << "[DB] Загрузка истории сообщений...";

    QList<DBMessage> list;
    QSqlQuery query("SELECT id, text, sender, timestamp, is_outgoing, status FROM local_messages ORDER BY timestamp ASC");

    while (query.next()) {
        DBMessage m;
        m.id = query.value(0).toInt();
        m.text = query.value(1).toString();
        m.sender = query.value(2).toString();
        m.timestamp = query.value(3).toLongLong();
        m.isOutgoing = query.value(4).toBool();
        m.status = query.value(5).toInt();
        list.append(m);
    }
    return list;
}

bool DatabaseManager::updateMessageStatus(int msgId, int newStatus)
{
    qDebug() << "[DB] Обновление статуса для ID" << msgId << "на статус" << newStatus;

    QSqlQuery query;
    query.prepare("UPDATE local_messages SET status = :status WHERE id = :id");
    query.bindValue(":status", newStatus);
    query.bindValue(":id", msgId);
    return query.exec();
}
