#include "databasemanager.h"
//#include "networkmanager.h"
#include "packetparser.h"
#include <QStringList>
#include <QDebug>
#include "sessionmanager.h"

bool PacketParser::isResponse(const QByteArray& data) {
    QString message = QString::fromUtf8(data);
    QStringList responseParams = message.split('\n', Qt::SkipEmptyParts);
    QStringList headerParams = responseParams.first().split(':');
    bool isResponse;
    headerParams.first().toInt(&isResponse);
    if (!isResponse) return false;
    return true;
}

// void PacketParser::setDatabaseManager(DatabaseManager* db) {
//     m_dbManager = db;
//     qDebug() << "[PacketParser] DatabaseManager установлен";
// }

QSharedPointer<Response> PacketParser::parseCode(const QByteArray &data){
    QString message = QString::fromUtf8(data);
    QStringList responseParams = message.split('\n', Qt::SkipEmptyParts);
    QStringList headerParams = responseParams.first().split(':');
    int responseCode = headerParams.first().toInt();
    QString responseMessage = headerParams[1].trimmed();
    // if (responseCode >= 300) {
    //     return parseErrors(responseCode, responseMessage);
    // }
    switch (responseCode) {
    case 200:
        if (responseMessage.contains("userID")) {
            return parseStatusUser(responseMessage);
        } else if (responseMessage.contains("messID")) {
            return parseStatusMess(responseMessage, true);
        } else {
            qDebug() << "ошибка при определении типа ответа с кодом 200";
            break;
        }
    case 201:
        if (responseMessage.contains("fileID")) {
            return parseFileShare(responseMessage);
        } else {
            return parseRegister();
        }
    case 204:
        if (responseMessage.contains("fileID")) {
            return parseFileDel(responseMessage);
        } else {
            return parseUnreg();
        }
    case 221:
        return parseExit();
    case 226:
        if (responseMessage.contains("Found")) return parseFindUser(responseParams.mid(1));
        //else if (responseMessage.contains("files"))
        //return parseFindFile(responseParams.mid(1));
        else if (responseMessage.contains("messages")) return parseHistory(responseParams.mid(1));
        //else
        //return parseErrors(responseCode, "Unknown 226 response");
    case 230:
        return parseLogin(responseMessage);
    case 301:
        qDebug() << "[PP] 301";
        if (responseMessage.contains("messID")) {
            int serverId = parseIdFromMessage(responseMessage);
            return QSharedPointer<StatusIdMessResponse>::create("awaiting", serverId, 0);
            // parseStatusMess(responseMessage, false);
        }
        break;
    case 202:
        qDebug() << "[PP] 202";
        if (responseMessage.contains("messID")) {
            int serverId = parseIdFromMessage(responseMessage);
            //m_dbManager->assignServerId(serverId, 1);
            //DatabaseManager::assignServerId(11, 1);
            //DatabaseManager::instance()->assignServerId(serverId, 1);
            // return QSharedPointer<StatusMessResponse>::create("mess", serverId, 1);
            return QSharedPointer<StatusIdMessResponse>::create("delivered", serverId, 1);
        }
        break;
    default:
        return parseErrors(responseCode, "unknown response.");
    }
    return parseErrors(404, "unknown response.");
}


int PacketParser::parseIdFromMessage(const QString &message) {
    int eqIndex = message.indexOf('=');
    if (eqIndex != -1) {
        return message.mid(eqIndex + 1).toInt();
    }
    return -1;
}

QSharedPointer<ErrorResponse> PacketParser::parseErrors(int code, const QString &description){
    return QSharedPointer<ErrorResponse>::create(code, description);
}

QSharedPointer<LoginResponse> PacketParser::parseLogin(const QString& message){
    int userId = message.mid(7, 3).toInt();
    return QSharedPointer<LoginResponse>::create(userId);
}

QSharedPointer<RegisterResponse> PacketParser::parseRegister(){
    return QSharedPointer<RegisterResponse>::create();
}

QSharedPointer<UnregResponse> PacketParser::parseUnreg(){
    return QSharedPointer<UnregResponse>::create();
}

QSharedPointer<ExitResponse> PacketParser::parseExit(){
    return QSharedPointer<ExitResponse>::create();
}

QSharedPointer<StatusUserResponse> PacketParser::parseStatusUser(const QString &message) {
    QStringList userInfo = message.split(' ');
    QString status = userInfo[0];
    int userId = userInfo[1].mid(7, 3).toInt();
    if (status == QString("online")) {
        return QSharedPointer<StatusUserResponse>::create(userId, true);
    } else {
        return QSharedPointer<StatusUserResponse>::create(userId, false);
    }
}

QSharedPointer<StatusIdMessResponse> PacketParser::parseStatusMess(const QString &message, bool isDelivered){
    int serverId = parseIdFromMessage(message);
    if (isDelivered){
        return QSharedPointer<StatusIdMessResponse>::create("delivered", serverId, 1);
    } else {
        //m_dbManager->assignServerId(serverId, 0);
        //DatabaseManager* db = DatabaseManager::instance();
        // if (db) {
        //     db->assignServerId(serverId, 0);
        // } else {
        //     qDebug() << "[PP] Критическая ошибка: DatabaseManager не создан!";
        // }

        //int serverId = parseIdFromMessage(responseMessage);
        //DatabaseManager::instance()->assignServerId(serverId, 0);
        // return QSharedPointer<StatusMessResponse>::create("mess", serverId, 0);
        return QSharedPointer<StatusIdMessResponse>::create("awaiting", serverId, 0);
    }
}

QSharedPointer<FileShareResponse> PacketParser::parseFileShare(const QString &message) {
    int fileId = message.last(3).toInt();
    return QSharedPointer<FileShareResponse>::create(fileId);
}

QSharedPointer<FileDelResponse> PacketParser::parseFileDel(const QString &message) {
    int fileId = message.last(3).toInt();
    return QSharedPointer<FileDelResponse>::create(fileId);
}

QSharedPointer<HistoryResponse> PacketParser::parseHistory(const QStringList &data) {
    const QString dateFormat = "yyyy-MM-dd hh:mm:ss";
    auto response = QSharedPointer<HistoryResponse>::create();
    for (const QString& line : data) {
        QStringList parts = line.split('\t');
        Message mess;
        mess.id = parts[0].toInt();
        mess.timestamp = QDateTime::fromString(parts[1], dateFormat);
        //mess.isOutgoing = (parts[2] == "true");
        //mess.sender = parts[3] + parts[4];
        mess.text = parts[5];
        mess.status = [parts] {
            if (parts[7] == "Sending") return 0;
            if (parts[7] == "Sent") return 1;
            if (parts[7] == "Delivered") return 2;
            if (parts[7] == "Read") return 3;
            return -1;
        }();
        response->messages.append(mess);
    }
    return response;
}

QSharedPointer<FindUserResponse> PacketParser::parseFindUser(const QStringList &data) {
    auto response = QSharedPointer<FindUserResponse>::create();
    for (const QString& line :data) {
        QStringList parts = line.split('\t');
        if (parts.size() >= 3) {
            User user;
            user.uid = parts[0].toInt();
            user.username = parts[1];
            user.description = parts[2];
            response->users.append(user);
        }
    }
    return response;
}

QVariant PacketParser::parseReceivedCommand(const QByteArray &data){
    QString command = QString::fromUtf8(data);
    if (command.split('\t').first() == "MESS") {
        return QVariant::fromValue(parseReceivedMessage(command));
    } else if (command.split('\t').first() == "MESS_FILE") {
        return QVariant::fromValue(parseReceivedFile(command));
    }
    return QVariant();
}

QSharedPointer<Message> PacketParser::parseReceivedMessage(const QString &data){
    //qDebug() << "Строка = " <<data;
    QStringList params = data.split('\t');
    qDebug() << "--- Получены данные для парсинга ---";
    for (int i = 0; i < params.size(); ++i) {
        qDebug() << "Index" << i << ":" << params[i];
    }
    qDebug() << "------------------------------------";
    int id = params[1].toInt();
    QString senderName = params[2];
    int user_id = params[3].toInt();
    QString text = params.mid(4).join('\t').trimmed();
    text.replace('\n', "");
    text.remove(QChar('\0'));
    //qDebug() << SessionManager::instance()->username();
    return QSharedPointer<Message>::create(id, senderName, user_id, SessionManager::instance()->username(), text, QDateTime::currentDateTime(), 0);
}

QSharedPointer<MessFile> PacketParser::parseReceivedFile(const QString &data){
    QStringList params = data.split('\t');
    qDebug() << "--- Получены данные для парсинга ---";
    for (int i = 0; i < params.size(); ++i) {
        qDebug() << "Index" << i << ":" << params[i];
    }
    qDebug() << "------------------------------------";
    int id = params[1].toInt();
    QString senderName = params[2];
    int user_id = params[3].toInt();
    QString text = params.mid(4, params.size() - 6).join('\t').trimmed();
    text.replace('\n', "");
    text.remove(QChar('\0'));
    //qDebug() << SessionManager::instance()->username();
    QString fileName = params[params.size() - 2];
    QSharedPointer<Message> messPart = QSharedPointer<Message>::create(id, senderName, user_id, SessionManager::instance()->username(), text, QDateTime::currentDateTime(), 0, 1, fileName);
    qint64 fileSize = params[params.size() - 1].toLongLong();
    QSharedPointer<FileInfo> filePart = QSharedPointer<FileInfo>::create(id, fileName, fileSize);
    return QSharedPointer<MessFile>::create(messPart, filePart);
}

void PacketParser::set_networkManager(NetworkManager* nm){
    m_networkManager = nm;
    qDebug() << "[PacketParser] NetworkManager установлен";
}
