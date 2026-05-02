#include "packetparser.h"
#include <QStringList>
#include <QDebug>
#include <QRegularExpression>

bool PacketParser::isResponse(const QByteArray& data) {
    QString message = QString::fromUtf8(data);
    QStringList responseParams = message.split('\n', Qt::SkipEmptyParts);
    if (responseParams.isEmpty()) return false;
    
    QStringList headerParams = responseParams.first().split(':');
    if (headerParams.isEmpty()) return false;
    
    bool isResponse;
    headerParams.first().toInt(&isResponse);
    return isResponse;
}

QSharedPointer<Response> PacketParser::parseCode(const QByteArray &data) {
    QString message = QString::fromUtf8(data);
    QStringList responseParams = message.split('\n', Qt::SkipEmptyParts);
    if (responseParams.isEmpty()) {
        return parseErrors(500, "Empty response");
    }
    
    QStringList headerParams = responseParams.first().split(':');
    if (headerParams.size() < 2) {
        return parseErrors(500, "Invalid response format");
    }
    
    int responseCode = headerParams.first().toInt();
    QString responseMessage = headerParams[1].trimmed();
    
    if (responseCode >= 300) {
        return parseErrors(responseCode, responseMessage);
    }
    
    switch (responseCode) {
    case 200:
        if (responseMessage.contains("online") || responseMessage.contains("offline")) {
            return parseStatusUser(responseMessage);
        } else if (responseMessage.contains("delivered")) {
            return parseStatusMess(responseMessage);
        }
        break;
    case 201:
        if (responseMessage.contains("Created")) {
            return parseRegister();
        } else if (responseMessage.contains("shared")) {
            return parseFileShare(responseMessage);
        }
        break;
    case 204:
        if (responseMessage.contains("No content")) {
            return parseUnreg();
        } else if (responseMessage.contains("removed")) {
            return parseFileDel(responseMessage);
        }
        break;
    case 221:
        return parseExit();
    case 226:
        if (responseMessage.contains("users")) {
            return parseFindUser(responseParams.mid(1));
        } else if (responseMessage.contains("messages")) {
            return parseHistory(responseParams.mid(1));
        }
        break;
    case 230:
        return parseLogin(responseMessage);
    default:
        break;
    }
    
    return parseErrors(404, "Unknown response");
}

QSharedPointer<LoginResponse> PacketParser::parseLogin(const QString& message) {
    // Ищем "userID:" в строке
    QRegularExpression regex("userID:(\\d+)");
    QRegularExpressionMatch match = regex.match(message);
    
    int userId = 0;
    if (match.hasMatch()) {
        userId = match.captured(1).toInt();
    }
    
    return QSharedPointer<LoginResponse>::create(userId);
}

QSharedPointer<ErrorResponse> PacketParser::parseErrors(int code, const QString &description) {
    return QSharedPointer<ErrorResponse>::create(code, description);
}

QSharedPointer<RegisterResponse> PacketParser::parseRegister() {
    return QSharedPointer<RegisterResponse>::create();
}

QSharedPointer<UnregResponse> PacketParser::parseUnreg() {
    return QSharedPointer<UnregResponse>::create();
}

QSharedPointer<ExitResponse> PacketParser::parseExit() {
    return QSharedPointer<ExitResponse>::create();
}

QSharedPointer<StatusUserResponse> PacketParser::parseStatusUser(const QString &message) {
    QRegularExpression regex("(online|offline)\\s+userID:(\\d+)");
    QRegularExpressionMatch match = regex.match(message);
    
    int userId = 0;
    bool isOnline = false;
    
    if (match.hasMatch()) {
        isOnline = (match.captured(1) == "online");
        userId = match.captured(2).toInt();
    }
    
    return QSharedPointer<StatusUserResponse>::create(userId, isOnline);
}

QSharedPointer<StatusMessResponse> PacketParser::parseStatusMess(const QString &message) {
    QRegularExpression regex("delivered\\s+messID:(\\d+)");
    QRegularExpressionMatch match = regex.match(message);
    
    int messId = 0;
    if (match.hasMatch()) {
        messId = match.captured(1).toInt();
    }
    
    return QSharedPointer<StatusMessResponse>::create(messId);
}

QSharedPointer<FileShareResponse> PacketParser::parseFileShare(const QString &message) {
    QRegularExpression regex("shared\\s+fileID:(\\d+)");
    QRegularExpressionMatch match = regex.match(message);
    
    int fileId = 0;
    if (match.hasMatch()) {
        fileId = match.captured(1).toInt();
    }
    
    return QSharedPointer<FileShareResponse>::create(fileId);
}

QSharedPointer<FileDelResponse> PacketParser::parseFileDel(const QString &message) {
    QRegularExpression regex("removed\\s+fileID:(\\d+)");
    QRegularExpressionMatch match = regex.match(message);
    
    int fileId = 0;
    if (match.hasMatch()) {
        fileId = match.captured(1).toInt();
    }
    
    return QSharedPointer<FileDelResponse>::create(fileId);
}

QSharedPointer<HistoryResponse> PacketParser::parseHistory(const QStringList &data) {
    auto response = QSharedPointer<HistoryResponse>::create();
    // TODO: реализовать парсинг истории
    return response;
}

QSharedPointer<FindUserResponse> PacketParser::parseFindUser(const QStringList &data) {
    auto response = QSharedPointer<FindUserResponse>::create();
    // TODO: реализовать парсинг пользователей
    return response;
}

QVariant PacketParser::parseReceivedCommand(const QByteArray &data) {
    QString command = QString::fromUtf8(data);
    if (command.startsWith("MESS")) {
        return QVariant::fromValue(parseReceivedMessage(command));
    }
    return QVariant();
}

QSharedPointer<Message> PacketParser::parseReceivedMessage(const QString &data) {
    QStringList params = data.split('\t');
    if (params.size() < 3) {
        return QSharedPointer<Message>::create();
    }
    
    int id = params[0].toInt();
    QString senderName = params[1];
    QString text = params.mid(2).join('\t');
    
    return QSharedPointer<Message>::create(id, text, senderName, QDateTime::currentDateTime(), false, 2);
}