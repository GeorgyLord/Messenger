#include "packetparser.h"
#include <QStringList>
#include <QDebug>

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
    
    if (responseCode == 230) {
        return parseLogin(responseMessage);
    }
    
    return parseErrors(404, "Unknown response");
}

QSharedPointer<LoginResponse> PacketParser::parseLogin(const QString& message) {
    int userId = 0;
    
    int pos = message.indexOf("userID:");
    if (pos != -1) {
        int start = pos + 7;
        QString numStr;
        for (int i = start; i < message.length(); i++) {
            QChar ch = message[i];
            if (ch.isDigit()) {
                numStr.append(ch);
            } else {
                break;
            }
        }
        if (!numStr.isEmpty()) {
            userId = numStr.toInt();
        }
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
    return QSharedPointer<StatusUserResponse>::create(0, false);
}

QSharedPointer<StatusMessResponse> PacketParser::parseStatusMess(const QString &message) {
    return QSharedPointer<StatusMessResponse>::create(0);
}

QSharedPointer<FileShareResponse> PacketParser::parseFileShare(const QString &message) {
    return QSharedPointer<FileShareResponse>::create(0);
}

QSharedPointer<FileDelResponse> PacketParser::parseFileDel(const QString &message) {
    return QSharedPointer<FileDelResponse>::create(0);
}

QSharedPointer<HistoryResponse> PacketParser::parseHistory(const QStringList &data) {
    return QSharedPointer<HistoryResponse>::create();
}

QSharedPointer<FindUserResponse> PacketParser::parseFindUser(const QStringList &data) {
    return QSharedPointer<FindUserResponse>::create();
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