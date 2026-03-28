#include "packetparser.h"
#include <QStringList>
#include <QDebug>

QSharedPointer<Response> PacketParser::parseCode(const QString &data){
    QStringList responseParams = data.split('\n', Qt::SkipEmptyParts);
    QStringList headerParams = responseParams.first().split(':');
    int responseCode = headerParams.first().toInt();
    QString responseMessage = headerParams[1].trimmed();
    if (responseCode >= 300) {
        return parseErrors(responseCode, responseMessage);
    }

    switch (responseCode) {
    case 200:
        if (responseMessage.contains("userID")) {
            return parseStatusUser(responseMessage);
        } else if (responseMessage.contains("messID")) {
            return parseStatusMess(responseMessage);
        } else {
            qDebug() << "ошибка при определении типа ответа с кодом 200";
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
        //if (messagePart.contains("users"))
            //return parseFindUser(responseParams.mid(1));
        //else if (messagePart.contains("files"))
            //return parseFindFile(responseParams.mid(1));
        //else if (messagePart.contains("messages"))
            return parseHistory(responseParams.mid(1));
        //else
            //return parseErrors(responseCode, "Unknown 226 response");
    case 230:
        return parseLogin(responseMessage);
    default:
        return parseErrors(responseCode, "unknown response.");
    }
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


QSharedPointer<StatusMessResponse> PacketParser::parseStatusMess(const QString &message){
    int messId = message.last(3).toInt();
    return QSharedPointer<StatusMessResponse>::create(messId);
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
        mess.dbId = parts[0].toInt();
        mess.timestamp = QDateTime::fromString(parts[1], dateFormat);
        mess.isOutgoing = (parts[2] == "true");
        mess.sender = parts[3] + parts[4];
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

