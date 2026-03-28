#ifndef PACKETPARSER_H
#define PACKETPARSER_H

#include <QSharedPointer>
#include <QString>
#include "responses.h"

class PacketParser
{
public:
    static QSharedPointer<Response> parseCode(const QString& data);
    static QSharedPointer<ErrorResponse> parseErrors(int code, const QString& description);
    static QSharedPointer<LoginResponse> parseLogin(const QString& message);
    static QSharedPointer<RegisterResponse> parseRegister();
    static QSharedPointer<UnregResponse> parseUnreg();
    static QSharedPointer<ExitResponse> parseExit();
    static QSharedPointer<StatusUserResponse> parseStatusUser(const QString& message);
    static QSharedPointer<StatusMessResponse> parseStatusMess(const QString& message);
    static QSharedPointer<FileShareResponse> parseFileShare(const QString& message);
    static QSharedPointer<FileDelResponse> parseFileDel(const QString& message);
    static QSharedPointer<HistoryResponse> parseHistory(const QStringList& data);
};

#endif // PACKETPARSER_H
