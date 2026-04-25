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
            id_chat INTEGER,
            text TEXT,
            sender TEXT,
            recipient TEXT,
            timestamp INTEGER,
            status INTEGER
        )
    )";

    QString createChatsTable = R"(
        CREATE TABLE IF NOT EXISTS local_chats (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            partner TEXT,
            last_message TEXT,
            timestamp INTEGER
        )
    )";

    if (!query.exec(createMsgTable)) {
        qDebug() << "[DatabaseManager] Ошибка создания таблицы local_messages:" << query.lastError().text();
        return false;
    }
    if (!query.exec(createChatsTable)) {
        qDebug() << "[DatabaseManager] Ошибка создания таблицы local_chats:" << query.lastError().text();
        return false;
    }

    return true;
}


int DatabaseManager::getChatIdByPartner(const QString &partnerName) {
    QSqlQuery query;
    query.prepare("SELECT id FROM local_chats WHERE partner = :p");
    query.bindValue(":p", partnerName);
    if (query.exec() && query.next()) {
        return query.value(0).toInt();
    }
    return -1;
}

bool DatabaseManager::createChat(const QString &partnerName)
{
    qDebug() << "[DB] Начинаем создание чата";
    if (partnerName.isEmpty() || partnerName == "Me") {
        qDebug() << "[DB] Ошибка: Неверное имя партнера для создания чата";
        return false;
    }

    QSqlQuery query;
    query.prepare("INSERT OR IGNORE INTO local_chats (partner, last_message, timestamp) "
                  "VALUES (:partner, :last_msg, :time)");

    query.bindValue(":partner", partnerName);
    query.bindValue(":last_msg", "Чат создан");
    query.bindValue(":time", QDateTime::currentSecsSinceEpoch());

    if (!query.exec()) {
        qDebug() << "DatabaseManager: Ошибка при создании чата:" << query.lastError().text();
        return false;
    }

    if (query.numRowsAffected() > 0) {
        qDebug() << "[DB] Создан новый чат с:" << partnerName;
        updatePartners();
    } else {
        qDebug() << "[DB] Чат с" << partnerName << "уже существует.";
    }

    return true;
}


int DatabaseManager::saveMessage(const QString &text, const QString &sender, const QString &recipient, int status, qint64 time)
{
    qDebug() << "[DB] Сохранение сообщения от" << sender << ":" << text;

    QString partner = (sender == "Me") ? recipient : sender;
    int chatId = getChatIdByPartner(partner);
    if (chatId == -1) {
        qDebug() << "[DB] Чат не найден, создаем новый для:" << partner;
        if (createChat(partner)) {
            chatId = getChatIdByPartner(partner);
        } else {
            return -1;
        }
    }

    QSqlQuery query;
    query.prepare("INSERT INTO local_messages (id_chat, text, sender, recipient, timestamp, status) "
                  "VALUES (:id_chat, :text, :sender, :recipient, :time, :status)");
    query.bindValue(":id_chat", chatId);
    query.bindValue(":text", text);
    query.bindValue(":sender", sender);
    query.bindValue(":recipient", recipient);
    query.bindValue(":time", time);
    query.bindValue(":status", status);

    if (query.exec()) {
        QSqlQuery chatUpdate;
        chatUpdate.prepare("UPDATE local_chats SET last_message = :m, timestamp = :t WHERE id = :id");
        chatUpdate.bindValue(":m", text);
        chatUpdate.bindValue(":t", time);
        chatUpdate.bindValue(":id", chatId);
        chatUpdate.exec();

        updatePartners();
        return query.lastInsertId().toInt();
    }
    qDebug() << "43290rtu290tr8342095";
    return -1;
}

QList<DBMessage> DatabaseManager::getHistory()
{
    qDebug() << "[DB] Загрузка истории сообщений...";

    QList<DBMessage> list;
    QSqlQuery query("SELECT id, text, sender, recipient, timestamp, status FROM local_messages ORDER BY timestamp ASC");

    while (query.next()) {
        DBMessage m;
        m.id = query.value(0).toInt();
        m.text = query.value(1).toString();
        m.sender = query.value(2).toString();
        m.recipient = query.value(3).toString();
        m.timestamp = query.value(4).toLongLong();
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
    QString sql = "SELECT partner FROM local_chats ORDER BY timestamp DESC";

    if (query.exec(sql)) {
        while (query.next()) {
            partners.append(query.value(0).toString());
        }
    }

    if (m_chatPartners != partners) {
        m_chatPartners = partners;
        emit chatPartnersChanged();
        qDebug() << "[DB] Список чатов обновлен";
    }
}

QList<DBMessage> DatabaseManager::getMessagesForContact(const QString &username)
{
    QList<DBMessage> list;
    QSqlQuery query;
    query.prepare(R"(
        SELECT id, text, sender, recipient, timestamp, status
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
        SELECT id, text, sender, recipient, timestamp, status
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


bool DatabaseManager::deleteChat(const QString &partnerName)
{
    qDebug() << "[DB] Полное удаление чата с:" << partnerName;
    QSqlQuery query;
    query.prepare("DELETE FROM local_messages WHERE sender = :name OR recipient = :name");
    query.bindValue(":name", partnerName);
    if (!query.exec()) {
        qDebug() << "[DatabaseManager] Ошибка удаления сообщений:" << query.lastError().text();
    }
    query.prepare("DELETE FROM local_chats WHERE partner = :name");
    query.bindValue(":name", partnerName);

    if (query.exec()) {
        updatePartners();
        return true;
    }

    qDebug() << "[DatabaseManager] Ошибка удаления чата:" << query.lastError().text();
    return false;
}
