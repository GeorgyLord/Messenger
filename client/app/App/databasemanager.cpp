#include "databasemanager.h"
#include "networkmanager.h"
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
    qDebug() << "[DatabaseManager] Попытка инициализации БД по пути:" << checkFile.absoluteFilePath();

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(path);

    if (!db.open()) {
        qDebug() << "DatabaseManager: Не удалось открыть базу данных:" << db.lastError().text();
        return false;
    }
    qDebug() << "[DatabaseManager] База данных открыта:" << path;
    return createTables();
}

bool DatabaseManager::createTables()
{
    qDebug() << "[DatabaseManager] Проверка/создание таблиц...";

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
            id_first_owner INTEGER,
            id_second_owner INTEGER,
            last_message TEXT,
            timestamp INTEGER
        )
    )";

    QString createUsersTable = R"(
        CREATE TABLE IF NOT EXISTS local_users (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            username TEXT,
            is_online BOOLEAN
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
    if (!query.exec(createUsersTable)) {
        qDebug() << "[DatabaseManager] Ошибка создания таблицы local_users:" << query.lastError().text();
        return false;
    }

    return true;
}

int DatabaseManager::getChatIdByPartner(int &id_partnerName) {
    int currentUserId = m_networkManager ? m_networkManager->getCurrentUserId() : -1;

    if (currentUserId == -1) {
        qDebug() << "[DB] Не удалось получить ID текущего пользователя";
        return -1;
    }
    return getChatIdByPartners(currentUserId, id_partnerName);
}

int DatabaseManager::getChatIdByPartners(int userId1, int userId2) {
    if (userId1 <= 0 || userId2 <= 0) {
        qDebug() << "[DB] Неверные ID пользователей:" << userId1 << userId2;
        return -1;
    }

    QSqlQuery query;
    query.prepare(R"(
        SELECT id FROM local_chats
        WHERE (id_first_owner = :user1 AND id_second_owner = :user2)
           OR (id_first_owner = :user2 AND id_second_owner = :user1)
        LIMIT 1
    )");
    query.bindValue(":user1", userId1);
    query.bindValue(":user2", userId2);

    if (query.exec() && query.next()) {
        int chatId = query.value(0).toInt();
        qDebug() << "[DB] Найден чат с ID:" << chatId << "для пользователей" << userId1 << "и" << userId2;
        return chatId;
    }

    qDebug() << "[DB] Чат не найден для пользователей" << userId1 << "и" << userId2;
    return -1;
}

bool DatabaseManager::createChat(const int &id_partner)
{
    int current_user_id = m_networkManager->getCurrentUserId();
    qDebug() << "[DB] Начинаем создание чата для"<<current_user_id <<"и" << id_partner;
    if (id_partner == -1 || current_user_id == -1) {
        qDebug() << "[DB] Ошибка: Неверные id для создания чата";
        return false;
    }

    QSqlQuery query;
    query.prepare("INSERT OR IGNORE INTO local_chats (id_first_owner, id_second_owner, last_message, timestamp) "
                  "VALUES (:id_first_owner, :id_second_owner, :last_msg, :time)");

    query.bindValue(":id_first_owner", current_user_id);
    query.bindValue(":id_second_owner", id_partner);
    query.bindValue(":last_msg", "Чат создан");
    query.bindValue(":time", QDateTime::currentSecsSinceEpoch());

    if (!query.exec()) {
        qDebug() << "DatabaseManager: Ошибка при создании чата:" << query.lastError().text();
        return false;
    }

    if (query.numRowsAffected() > 0) {
        qDebug() << "[DB] Создан новый чат с:" << current_user_id << "и" << id_partner;
        updatePartners();
    } else {
        qDebug() << "[DB] Чат с" << current_user_id << "и" << id_partner << "уже существует.";
    }

    return true;
}


int DatabaseManager::saveMessage(const QString &text, const int &id_sender, const int &id_recipient, int status, qint64 time)
{
    qDebug() << "[DB] Сохранение сообщения от" << id_sender << ":" << text;

    int chatId = getChatIdByPartners(id_sender, id_recipient);
    if (chatId == -1) {
        //qDebug() << "[DB] Чат не найден, создаем новый для:" << partner;
        // if (createChat(sender, recipient)) {
        //     chatId = getChatIdByPartner(partner);
        // } else {
        //     return -1;
        // }
    }

    QSqlQuery query;
    query.prepare("INSERT INTO local_messages (id_chat, text, sender, recipient, timestamp, status) "
                  "VALUES (:id_chat, :text, :sender, :recipient, :time, :status)");
    query.bindValue(":id_chat", chatId);
    query.bindValue(":text", text);
    query.bindValue(":sender", id_sender);
    query.bindValue(":recipient", id_recipient);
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
        m.id_sender = query.value(2).toInt();
        m.id_recipient = query.value(3).toInt();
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

    int currentUserId = m_networkManager ? m_networkManager->getCurrentUserId() : -1;

    if (currentUserId == -1) {
        qDebug() << "[DB] Не удалось получить ID текущего пользователя для обновления списка чатов";
        return;
    }

    QString sql = R"(
        SELECT
            CASE
                WHEN id_first_owner = :currentUserId THEN id_second_owner
                ELSE id_first_owner
            END as partner_id
        FROM local_chats
        WHERE id_first_owner = :currentUserId
           OR id_second_owner = :currentUserId
        ORDER BY timestamp DESC
    )";

    query.prepare(sql);
    query.bindValue(":currentUserId", currentUserId);

    if (query.exec()) {
        while (query.next()) {
            int partnerId = query.value(0).toInt();
            QString partnerName = getUsernameById(partnerId);

            if (partnerName.isEmpty()) {
                partnerName = QString::number(partnerId);
            }

            partners.append(partnerName);
        }
    } else {
        qDebug() << "[DB] Ошибка получения списка чатов:" << query.lastError().text();
    }

    if (m_chatPartners != partners) {
        m_chatPartners = partners;
        emit chatPartnersChanged();
        qDebug() << "[DB] Список чатов обновлен. Найдено чатов:" << partners.size();
    }
}

QList<DBMessage> DatabaseManager::getMessagesByChatId(int chatId) {
    QList<DBMessage> messages;

    if (chatId <= 0) {
        qDebug() << "[DB] Неверный ID чата:" << chatId;
        return messages;
    }

    QSqlQuery query;
    query.prepare(R"(
        SELECT id, text, sender, recipient, timestamp, status
        FROM local_messages
        WHERE id_chat = :chatId
        ORDER BY timestamp ASC
    )");
    query.bindValue(":chatId", chatId);

    if (query.exec()) {
        while (query.next()) {
            DBMessage m;
            m.id = query.value(0).toInt();
            m.text = query.value(1).toString();
            m.id_sender = query.value(2).toInt();
            m.id_recipient = query.value(3).toInt();
            m.timestamp = query.value(4).toLongLong();
            m.status = query.value(5).toInt();

            int currentUserId = m_networkManager ? m_networkManager->getCurrentUserId() : -1;
            m.isOutgoing = (m.id_sender == currentUserId);

            messages.append(m);
        }
    } else {
        qDebug() << "[DB] Ошибка получения сообщений:" << query.lastError().text();
    }

    return messages;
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
            m.id_sender = query.value(2).toInt();
            m.id_recipient = query.value(3).toInt();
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
            m.id_sender = query.value(2).toInt();
            m.id_recipient = query.value(3).toInt();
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


QString DatabaseManager::getUsernameById(int userId){
    if (userId == -1) {
        qDebug() << "[DB] getUsernameById: Invalid user ID";
        return QString();
    }

    QSqlQuery query;
    query.prepare("SELECT username FROM local_users WHERE id = :id");
    query.bindValue(":id", userId);

    if (query.exec() && query.next()) {
        return query.value(0).toString();
    }

    qDebug() << "[DB] User not found with ID:" << userId;
    return QString();
}

int DatabaseManager::getUserIdByUsername(const QString &username)
{
    if (username.isEmpty()) {
        qDebug() << "[DB] getUserIdByUsername: Пустое имя пользователя";
        return -1;
    }

    QSqlQuery query;
    query.prepare("SELECT id FROM local_users WHERE username = :username");
    query.bindValue(":username", username);

    if (query.exec() && query.next()) {
        int userId = query.value(0).toInt();
        qDebug() << "[DB] Найден пользователь:" << username << "с ID:" << userId;
        return userId;
    }

    qDebug() << "[DB] Пользователь не найден:" << username;
    return -1;
}

bool DatabaseManager::userExists(const QString &username)
{
    return getUserIdByUsername(username) != -1;
}

bool DatabaseManager::userExists(int userId)
{
    return getUsernameById(userId).isEmpty() == false;
}


int DatabaseManager::addUser(const QString &username)
{
    return addUser(username, false);
}

int DatabaseManager::addUser(const QString &username, bool isOnline)
{
    if (username.isEmpty()) {
        qDebug() << "[DB] addUser: Ошибка - пустое имя пользователя";
        return -1;
    }
    //int existingId = getUserIdByUsername(username);
    // if (existingId != -1) {
    //     qDebug() << "[DB] Пользователь" << username << "уже существует с ID:" << existingId;
    //     return existingId;
    // }

    QSqlQuery query;
    query.prepare("INSERT INTO local_users (username, is_online) VALUES (:username, :is_online)");
    query.bindValue(":username", username);
    query.bindValue(":is_online", isOnline ? 1 : 0);

    if (!query.exec()) {
        qDebug() << "[DB] Ошибка при добавлении пользователя:" << query.lastError().text();
        return -1;
    }

    int newId = query.lastInsertId().toInt();
    qDebug() << "[DB] Добавлен новый пользователь:" << username << "с ID:" << newId;

    return newId;
}


void DatabaseManager::set_networkManager(NetworkManager* nm){
    m_networkManager = nm;
    qDebug() << "[DatabaseManager] NetworkManager установлен";
}
