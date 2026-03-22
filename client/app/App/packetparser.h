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
    static QSharedPointer<LoginResponse> parseLogin(int id);
    static QSharedPointer<RegisterResponse> parseRegister();
};

#endif // PACKETPARSER_H
