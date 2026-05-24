#include "databasemanager.h"
#include "networkmanager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QStandardPaths>
#include <QProcess>
// #include <QDesktopServices>
#include <QDir>
#include <QFileInfo> // для вывода абсолютного пути
#include "sessionmanager.h"


//static DatabaseManager* _instance = nullptr;
DatabaseManager* DatabaseManager::m_instance = nullptr;

DatabaseManager* DatabaseManager::instance() {
    return m_instance;
    //return _instance;
}

DatabaseManager::DatabaseManager(QObject *parent) : QObject(parent) {
    m_instance = this;
    //_instance = this;
}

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

    //PRIMARY KEY AUTOINCREMENT
    // status: 0=Sending, 1=Read
    // server_id INTEGER UNIQUE NOT NULL,
    QString createMsgTable = R"(
        CREATE TABLE IF NOT EXISTS local_messages (
            id_local INTEGER PRIMARY KEY AUTOINCREMENT,
            id_server INTEGER DEFAULT -1,
            id_chat INTEGER,
            text TEXT,
            sender TEXT,
            recipient TEXT,
            timestamp INTEGER,
            status INTEGER,
            is_file INTEGER DEFAULT 0,
            file_path TEXT
        )
    )";

    QString createChatsTable = R"(
        CREATE TABLE IF NOT EXISTS local_chats (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            first_owner TEXT,
            second_owner TEXT,
            last_message TEXT,
            timestamp INTEGER
        )
    )";

    QString createUsersTable = R"(
        CREATE TABLE IF NOT EXISTS local_users (
            user_id INTEGER PRIMARY KEY,
            username TEXT NOT NULL UNIQUE,
            description TEXT,
            is_online INTEGER NOT NULL DEFAULT 0,
            last_seen_ts INTEGER
        )
    )";

    QString createFilesTable = R"(
        CREATE TABLE IF NOT EXISTS local_files (
            id_local INTEGER PRIMARY KEY AUTOINCREMENT,
            id_server INTEGER DEFAULT -1,
            filename TEXT,
            local_path TEXT UNIQUE,
            filesize_bytes INTEGER DEFAULT 0,
            progress REAL DEFAULT 0.0,
            is_download INTEGER DEFAULT 0,
            status TEXT,
            crc32 TEXT,
            added_at INTEGER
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
    if (!query.exec(createFilesTable)) {
        qDebug() << "[DatabaseManager] Ошибка создания таблицы local_files:" << query.lastError().text();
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

int DatabaseManager::createChat(const QString &partner)
{
    QString current_username = SessionManager::instance()->username();

    if (current_username.isEmpty() || partner.isEmpty()) {
        qDebug() << "[DB] Ошибка: Имя пользователя или партнера пустое";
        return -1;
    }

    int existingId = getChatIdByUsernames(current_username, partner);
    if (existingId != -1) {
        qDebug() << "[DB] Чат с" << partner << "уже существует, ID:" << existingId;
        return existingId;
    }

    qDebug() << "[DB] Начинаем создание чата для" << current_username << "и" << partner;

    QSqlQuery query;
    query.prepare("INSERT INTO local_chats (first_owner, second_owner, last_message, timestamp) "
                  "VALUES (:first_owner, :second_owner, :last_msg, :time)");

    query.bindValue(":first_owner", current_username);
    query.bindValue(":second_owner", partner);
    query.bindValue(":last_msg", "Чат создан");
    query.bindValue(":time", QDateTime::currentSecsSinceEpoch());

    if (!query.exec()) {
        qDebug() << "DatabaseManager: Ошибка при вставке чата:" << query.lastError().text();
        return -1;
    }

    int newId = query.lastInsertId().toInt();
    qDebug() << "[DB] Создан новый чат с ID:" << newId;

    updatePartners();

    return newId;
}


int DatabaseManager::saveMessage(int id_server, int id_chat, const QString &text, const QString &sender, const QString &recipient, int status, qint64 timestamp, bool isFile, QString filePath)
{
    qDebug() << "[DB] Сохранение сообщения с конкретным ID:" << id_server << "в id-чат" << id_chat;

    if (id_chat <= 0) {
        qDebug() << "[DB] Ошибка: Неверный id_chat";
        return -1;
    }

    if (id_server != -1) {
        QSqlQuery checkQuery;
        checkQuery.prepare("SELECT id_local FROM local_messages WHERE id_server = :sid");
        checkQuery.bindValue(":sid", id_server);

        if (checkQuery.exec() && checkQuery.next()) {
            int existingLocalId = checkQuery.value(0).toInt();
            qDebug() << "[DB] Сообщение с id_server =" << id_server << "уже существует id_local =" << existingLocalId;
            return existingLocalId;
        }
    }

    qDebug() << "[DB] Сохранение сообщения. Server ID:" << id_server << "в чат:" << id_chat;

    QSqlQuery query;
    query.prepare(R"(
        INSERT INTO local_messages (id_server, id_chat, text, sender, recipient, timestamp, status, is_file, file_path)
        VALUES (:id_server, :id_chat, :text, :sender, :recipient, :time, :status, :is_file, :file_path)
    )");

    query.bindValue(":id_server", id_server);
    query.bindValue(":id_chat", id_chat);
    query.bindValue(":text", text);
    query.bindValue(":sender", sender);
    query.bindValue(":recipient", recipient);
    query.bindValue(":time", timestamp);
    query.bindValue(":status", status);
    query.bindValue(":is_file", isFile ? 1 : 0);
    query.bindValue(":file_path", filePath);

    qDebug() << "Время сохранения сообщения "<<timestamp;

    if (!query.exec()) {
        qDebug() << "[DB] Ошибка вставки сообщения с ID" << id_server << ":" << query.lastError().text();
        return -1;
    }

    int localId = query.lastInsertId().toInt();

    QSqlQuery chatUpdate;
    chatUpdate.prepare("UPDATE local_chats SET last_message = :text, timestamp = :time WHERE id = :id_chat");
    chatUpdate.bindValue(":text", text);
    chatUpdate.bindValue(":time", timestamp);
    chatUpdate.bindValue(":id_chat", id_chat);
    chatUpdate.exec();

    //updatePartners();

    return localId;
}

bool DatabaseManager::assignServerId(int serverId, int newStatus)
{
    qDebug() << "[DB] Привязка серверного ID" << serverId << "к ожидающему сообщению";

    QSqlQuery findQuery;
    findQuery.prepare(R"(
        SELECT id_local FROM local_messages
        WHERE id_server = -1
        ORDER BY timestamp ASC
        LIMIT 1
    )");

    if (findQuery.exec() && findQuery.next()) {
        int localId = findQuery.value(0).toInt();

        QSqlQuery updateQuery;
        updateQuery.prepare("UPDATE local_messages SET id_server = :sid, status = :status WHERE id_local = :lid");
        updateQuery.bindValue(":sid", serverId);
        updateQuery.bindValue(":status", newStatus);
        updateQuery.bindValue(":lid", localId);

        if (updateQuery.exec()) {
            qDebug() << "[DB] Сообщение id_local =" << localId << "теперь имеет id_server =" << serverId;
            return true;
        }
    }

    qDebug() << "[DB] Нет сообщений, ожидающих назначения id_server";
    return false;
}

QList<DBMessage> DatabaseManager::getHistory()
{
    qDebug() << "[DB] Загрузка истории сообщений...";

    QList<DBMessage> list;
    QSqlQuery query("SELECT id, text, sender, recipient, timestamp, status FROM local_messages ORDER BY timestamp ASC");

    while (query.next()) {
        DBMessage m;
        m.id_local  = query.value("id_local").toInt();
        m.id_server = query.value("id_server").toInt();
        m.text = query.value(2).toString();
        m.id_sender = query.value(3).toInt();
        m.id_recipient = query.value(4).toInt();
        m.timestamp = query.value(5).toLongLong();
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

    QString me = SessionManager::instance()->username();

    if (me.isEmpty()) {
        qDebug() << "[DB] updatePartners: Имя пользователя пусто (не авторизован). Очистка списка.";
        m_chatPartners.clear();
        emit chatPartnersChanged();
        return;
    }

    QString sql = R"(
        SELECT
            CASE
                WHEN first_owner = :me1 THEN second_owner
                ELSE first_owner
            END as partner_name
        FROM local_chats
        WHERE first_owner = :me2 OR second_owner = :me3
        ORDER BY timestamp DESC
    )";

    query.prepare(sql);
    query.bindValue(":me1", me);
    query.bindValue(":me2", me);
    query.bindValue(":me3", me);

    if (query.exec()) {
        while (query.next()) {
            QString name = query.value(0).toString();
            if (!name.isEmpty()) {
                partners.append(name);
            }
        }
    } else {
        qDebug() << "[DB] Ошибка updatePartners SQL:" << query.lastError().text();
    }

    if (m_chatPartners != partners) {
        m_chatPartners = partners;
        emit chatPartnersChanged();
        qDebug() << "[DB] Список чатов обновлен для" << me << ". Найдено:" << partners.size();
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
        SELECT id_local, id_server, text, sender, recipient, timestamp, status
        FROM local_messages
        WHERE id_chat = :chatId
        ORDER BY timestamp ASC
    )");
    query.bindValue(":chatId", chatId);

    if (query.exec()) {
        while (query.next()) {
            DBMessage m;
            m.id_local  = query.value(0).toInt();
            m.id_server = query.value(1).toInt();
            m.text = query.value(2).toString();
            m.id_sender = query.value(3).toInt();
            m.id_recipient = query.value(4).toInt();
            m.timestamp = query.value(5).toLongLong();
            m.status = query.value(6).toInt();

            int currentUserId = m_networkManager ? m_networkManager->getCurrentUserId() : -1;
            m.isOutgoing = (m.id_sender == currentUserId);

            messages.append(m);
        }
    } else {
        qDebug() << "[DB] Ошибка получения сообщений:" << query.lastError().text();
    }

    return messages;
}

QList<DBMessage> DatabaseManager::getMessagesForContact(const QString &contactName)
{
    QList<DBMessage> list;
    QString me = SessionManager::instance()->username();

    if (me.isEmpty() || contactName.isEmpty()) {
        return list;
    }

    QSqlQuery query;
    query.prepare(R"(
        SELECT id_local, id_server, text, sender, recipient, timestamp, status, is_file, file_path
        FROM local_messages
        WHERE (sender = :contact AND recipient = :me)
           OR (sender = :me AND recipient = :contact)
        ORDER BY timestamp ASC
    )");
    query.bindValue(":contact", contactName);
    query.bindValue(":me", me);

    if (query.exec()) {
        while (query.next()) {
            DBMessage m;
            m.id_local = query.value(0).toInt();
            m.id_server = query.value(1).toInt();
            m.text = query.value(2).toString();
            m.sender = query.value(3).toString();
            m.timestamp = query.value(5).toLongLong();
            m.status = query.value(6).toInt();
            m.isFile = query.value(7).toBool();
            m.filePath = query.value(8).toString();
            list.append(m);
        }
    } else {
        qDebug() << "[DB] Ошибка получения сообщений для" << contactName << ":" << query.lastError().text();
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
            m.id_local = query.value("id_local").toInt();
            m.id_server = query.value("id_server").toInt();
            m.text = query.value(2).toString();
            m.id_sender = query.value(3).toInt();
            m.id_recipient = query.value(4).toInt();
            m.timestamp = query.value(5).toLongLong();
            m.status = query.value(6).toInt();

            // m.text = query.value(1).toString();
            // m.id_sender = query.value(2).toInt();
            // m.id_recipient = query.value(3).toInt();
            // m.timestamp = query.value(4).toLongLong();
            // m.isOutgoing = query.value(5).toBool();
            // m.status = query.value(6).toInt();
            // list.append(m);
        }
    }
    return list;
}


bool DatabaseManager::deleteChat(const QString &partnerName)
{
    this->deleteMessagesBySender(partnerName);

    QString me = SessionManager::instance()->username();

    if (me.isEmpty() || partnerName.isEmpty()) {
        qDebug() << "[DB] Ошибка удаления: пустые имена пользователей";
        return false;
    }

    qDebug() << "[DB] Удаление записи чата с:" << partnerName << "(сообщения сохраняются)";

    QSqlQuery query;
    query.prepare(R"(
        DELETE FROM local_chats
        WHERE (first_owner = :me1 AND second_owner = :p1)
           OR (first_owner = :p2 AND second_owner = :me2)
    )");

    query.bindValue(":me1", me);
    query.bindValue(":p1", partnerName);
    query.bindValue(":p2", partnerName);
    query.bindValue(":me2", me);

    if (query.exec()) {
        qDebug() << "[DB] Запись чата удалена из списка";
        updatePartners();
        return true;
    }

    qDebug() << "[DB] Ошибка SQL при удалении чата:" << query.lastError().text();
    return false;
}


QString DatabaseManager::getUsernameById(int userId){
    if (userId == -1) {
        qDebug() << "[DB] getUsernameById: Invalid user ID";
        return QString();
    }

    QSqlQuery query;
    query.prepare("SELECT username FROM local_users WHERE user_id = :id");
    query.bindValue(":id", userId);

    if (query.exec() && query.next()) {
        return query.value(0).toString();
    }

    qDebug() << "[DB] User not found with ID:" << userId;
    return QString();
}

int DatabaseManager::getUserIdByUsername(const QString &username)
{
    //qDebug() << "[DB] Ищем id пользователя:"<<username;
    if (username.isEmpty()) {
        qDebug() << "[DB] getUserIdByUsername: Пустое имя пользователя";
        return -1;
    }

    QSqlQuery query;
    query.prepare("SELECT user_id FROM local_users WHERE username = :username");
    query.bindValue(":username", username);

    if (query.exec() && query.next()) {
        int userId = query.value(0).toInt();
        //qDebug() << "[DB] Найден пользователь:" << username << "с ID:" << userId;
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


// int DatabaseManager::addUser(const QString &username)
// {
//     return addUser(username, false);
// }

bool DatabaseManager::addUser(int userId, const QString &username, const QString description, int isOnline, int last_seen)
{
    if (userId <= 0) {
        qDebug() << "[DB] addUser: Ошибка - неверный ID пользователя:" << userId;
        return false;
    }

    if (username.isEmpty()) {
        qDebug() << "[DB] addUser: Ошибка - пустое имя пользователя";
        return false;
    }

    QSqlQuery query;
    query.prepare(R"(
        INSERT OR REPLACE INTO local_users (user_id, username, description, is_online, last_seen_ts)
        VALUES (:uid, :name, :desc, :online, :ts)
    )");

    query.bindValue(":uid", userId);
    query.bindValue(":name", username);
    query.bindValue(":desc", description);
    query.bindValue(":online", isOnline);
    query.bindValue(":ts", last_seen);

    if (!query.exec()) {
        qDebug() << "[DB] Ошибка при добавлении/обновлении пользователя:" << query.lastError().text();
        return false;
    }

    qDebug() << "[DB] Пользователь успешно добавлен/обновлен:" << username
             << "ID:" << userId
             << "Online:" << (isOnline ? "Yes" : "No");

    return true;
}


void DatabaseManager::set_networkManager(NetworkManager* nm){
    m_networkManager = nm;
    qDebug() << "[DatabaseManager] NetworkManager установлен";
}


int DatabaseManager::getChatIdByUsernames(const QString &user1, const QString &user2) {
    if (user1.isEmpty() || user2.isEmpty()) return -1;

    QSqlQuery query;
    query.prepare(R"(
        SELECT id FROM local_chats
        WHERE (first_owner = :u1_a AND second_owner = :u2_a)
           OR (first_owner = :u2_b AND second_owner = :u1_b)
        LIMIT 1
    )");

    query.bindValue(":u1_a", user1);
    query.bindValue(":u2_a", user2);
    query.bindValue(":u2_b", user2);
    query.bindValue(":u1_b", user1);

    if (query.exec() && query.next()) {
        return query.value(0).toInt();
    }

    return -1;
}

bool DatabaseManager::getUserOnlineStatus(const QString &username)
{
    if (username.isEmpty()) return false;

    QSqlQuery query;
    query.prepare("SELECT is_online FROM local_users WHERE username = :name");
    query.bindValue(":name", username);

    if (query.exec() && query.next()) {
        bool online = query.value(0).toInt() == 1;
        qDebug() << "[DB] Статус пользователя" << username << ":" << (online ? "online" : "offline");
        return online;
    }

    qDebug() << "[DB->getUserOnlineStatus] пользователь не найден:" << username;
    return false;
}


bool DatabaseManager::openFolderAndSelectFile(const QString &localPath) {
    qDebug() << "[DM->openFolderAndSelectFile]";
    if (localPath.isEmpty()) {
        return false;
    }

    QFileInfo fileInfo(localPath);
    if (!fileInfo.exists()) {
        qDebug() << "Путь не существует:" << localPath;
        return false;
    }

    QString nativePath = QDir::toNativeSeparators(localPath);

#if defined(Q_OS_WIN)
    return QProcess::startDetached("explorer.exe", {"/select,", nativePath});
#elif defined(Q_OS_MAC)
    return QProcess::startDetached("open", {"-R", nativePath});
#else
    return QDesktopServices::openUrl(QUrl::fromLocalFile(fileInfo.absolutePath()));
#endif
}


bool DatabaseManager::saveFileRecord(const QString &filename, const QString &path, qint64 size, double progress, const QString &status, bool isDownload)
{
    qDebug() << "[DM] сохраняю в бд запись об отслеживаемом файле: " << filename << "size (байт) =" << size;
    QSqlQuery query;
    query.prepare(R"(
        INSERT OR REPLACE INTO local_files
        (filename, local_path, filesize_bytes, progress, status, is_download, added_at)
        VALUES (:name, :path, :size, :prog, :stat, :is_dl, :time)
    )");

    query.bindValue(":name", filename);
    query.bindValue(":path", path);
    query.bindValue(":size", size);
    query.bindValue(":prog", progress);
    query.bindValue(":stat", status);
    query.bindValue(":is_dl", isDownload ? 1 : 0);
    query.bindValue(":time", QDateTime::currentSecsSinceEpoch());

    if (!query.exec()) {
        qDebug() << "[DB] Ошибка сохранения файла:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::updateFileProgress(const QString &path, double progress, const QString &status) {
    QSqlQuery query;
    query.prepare("UPDATE local_files SET progress = :prog, status = :stat WHERE local_path = :path");
    query.bindValue(":prog", progress);
    query.bindValue(":stat", status);
    query.bindValue(":path", path);
    return query.exec();
}


QList<QVariantMap> DatabaseManager::getAllFiles()
{
    QList<QVariantMap> files;
    QSqlQuery query("SELECT filename, local_path, filesize_bytes, progress, is_download, status FROM local_files");

    while (query.next()) {
        QVariantMap fileData;
        fileData["fileName"] = query.value(0).toString();
        fileData["localPath"] = query.value(1).toString();
        fileData["fileSize"] = query.value(2).toLongLong();
        fileData["progress"] = query.value(3).toDouble();
        fileData["isDownload"] = query.value(4).toBool();
        fileData["status"] = query.value(5).toString();
        fileData["speed"] = "0 КБ/с";

        files.append(fileData);
    }
    return files;
}


bool DatabaseManager::deleteFileRecord(const QString &path) {
    if (path.isEmpty()) return false;

    QSqlQuery query;
    query.prepare("DELETE FROM local_files WHERE local_path = :path");
    query.bindValue(":path", path);

    if (!query.exec()) {
        qDebug() << "[DB] Ошибка удаления файла из БД:" << query.lastError().text();
        return false;
    }

    qDebug() << "[DB] Файл удален из базы:" << path;
    return true;
}


bool DatabaseManager::clearSharedFiles(const QString &folderPath) {
    if (folderPath.isEmpty()) {
        return false;
    }

    QSqlQuery query;
    query.prepare("DELETE FROM local_files WHERE is_download = 0 AND local_path LIKE :path");

    QString pattern = folderPath;
    if (!pattern.endsWith('/') && !pattern.endsWith('\\')) {
        pattern += "/";
    }
    pattern += "%";

    query.bindValue(":path", pattern);

    if (!query.exec()) {
        qDebug() << "[DB] Ошибка очистки файлов папки:" << folderPath << query.lastError().text();
        return false;
    }

    qDebug() << "[DB] Старые раздачи из папки удалены:" << folderPath;
    return true;
}
