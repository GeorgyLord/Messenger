#ifndef PACKETPARSER_H
#define PACKETPARSER_H

#include <QSharedPointer>
#include <QString>
#include <QVariant>
#include "responses.h"

class PacketParser
{
public:
    static bool isResponse(const QByteArray& data);
    static QSharedPointer<Response> parseCode(const QByteArray& data);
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
    static QSharedPointer<FindUserResponse> parseFindUser(const QStringList& data);
    static QVariant parseReceivedCommand(const QByteArray& data);
    static QSharedPointer<Message> parseReceivedMessage(const QString& data);
    NetworkManager* m_networkManager = nullptr;
    void set_networkManager(NetworkManager* nm);
    static int parseIdFromMessage(const QString &message);
    // void setDatabaseManager(DatabaseManager* db);

private:
    // DatabaseManager* m_dbManager = nullptr;
};

#endif // PACKETPARSER_H
