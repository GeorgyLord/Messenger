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

    // status: 0=Sending, 1=Read
    QString createMsgTable = R"(
        CREATE TABLE IF NOT EXISTS local_messages (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            text TEXT,
            sender TEXT,
            recipient TEXT,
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

int DatabaseManager::saveMessage(const QString &text, const QString &sender, const QString &recipient, bool isOutgoing, int status, qint64 time)
{
    qDebug() << "[DB] Сохранение сообщения от" << sender << ":" << text;

    QSqlQuery query;
    query.prepare("INSERT INTO local_messages (text, sender, recipient, timestamp, is_outgoing, status) "
                  "VALUES (:text, :sender, :recipient, :time, :is_outgoing, :status)");

    query.bindValue(":text", text);
    query.bindValue(":sender", sender);
    query.bindValue(":recipient", recipient);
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
    QSqlQuery query("SELECT id, text, sender, recipient, timestamp, is_outgoing, status FROM local_messages ORDER BY timestamp ASC");

    while (query.next()) {
        DBMessage m;
        m.id = query.value(0).toInt();
        m.text = query.value(1).toString();
        m.sender = query.value(2).toString();
        m.recipient = query.value(3).toString();
        m.timestamp = query.value(4).toLongLong();
        m.isOutgoing = query.value(5).toBool();
        m.status = query.value(6).toInt();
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


bool DatabaseManager::deleteMessagesBySender(const QString &userName)
{
    qDebug() << "[DB] Полная очистка чата с:" << userName;
    QSqlQuery query;

    query.prepare("DELETE FROM local_messages WHERE sender = :name OR recipient = :name");
    query.bindValue(":name", userName);

    if (!query.exec()) {
        qDebug() << "DatabaseManager: Ошибка удаления:" << query.lastError().text();
        return false;
    }
    return true;
}


void DatabaseManager::updatePartners() {
    QStringList partners;
    QSqlQuery query;

    QString sql = R"(
        SELECT DISTINCT contact FROM (
            SELECT recipient AS contact FROM local_messages WHERE recipient != 'Me'
            UNION
            SELECT sender AS contact FROM local_messages WHERE sender != 'Me'
        ) WHERE contact IS NOT NULL ORDER BY contact COLLATE NOCASE
    )";

    if (query.exec(sql)) {
        while (query.next()) {
            partners.append(query.value(0).toString());
        }
    }

    if (m_chatPartners != partners) {
        m_chatPartners = partners;
        emit chatPartnersChanged();
        qDebug() << "[DB] Список чатов обновлен:" << m_chatPartners;
    }
}

QList<DBMessage> DatabaseManager::getMessagesForContact(const QString &username)
{
    QList<DBMessage> list;
    QSqlQuery query;
    query.prepare(R"(
        SELECT id, text, sender, recipient, timestamp, is_outgoing, status
        FROM local_messages
        WHERE (sender = :contact AND recipient = 'Me')
           OR (sender = 'Me' AND recipient = :contact)
        ORDER BY timestamp ASC
    )");
    query.bindValue(":contact", username);

    if (query.exec()) {
        while (query.next()) {
            DBMessage m;
            m.id = query.value(0).toInt();
            m.text = query.value(1).toString();
            m.sender = query.value(2).toString();
            m.recipient = query.value(3).toString();
            m.timestamp = query.value(4).toLongLong();
            m.isOutgoing = query.value(5).toBool();
            m.status = query.value(6).toInt();
            list.append(m);
        }
    }
    return list;
}




QList<DBMessage> DatabaseManager::getHistoryForContact(const QString &contactName)
{
    QList<DBMessage> list;
    QSqlQuery query;
    query.prepare(R"(
        SELECT id, text, sender, recipient, timestamp, is_outgoing, status
        FROM local_messages
        WHERE (sender = :contact AND recipient = 'Me')
           OR (sender = 'Me' AND recipient = :contact)
        ORDER BY timestamp ASC
    )");
    query.bindValue(":contact", contactName);

    if (query.exec()) {
        while (query.next()) {
            DBMessage m;
            m.id = query.value(0).toInt();
            m.text = query.value(1).toString();
            m.sender = query.value(2).toString();
            m.recipient = query.value(3).toString();
            m.timestamp = query.value(4).toLongLong();
            m.isOutgoing = query.value(5).toBool();
            m.status = query.value(6).toInt();
            list.append(m);
        }
    }
    return list;
}
