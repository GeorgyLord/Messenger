#include "packetparser.h"
#include <QStringList>

QSharedPointer<Response> PacketParser::parseCode(const QString &data){
    QStringList responseParams = data.split('\t');
    int responseCode = responseParams.first().remove(QChar(':')).toInt();
    if (responseCode >= 300) {
        return parseErrors(responseCode, responseParams[1]);
    }

    switch (responseCode) {
    case 201:
        return parseRegister();
    case 230:
    {
        int userId = responseParams[1].remove(0, 7).toInt();
        return parseLogin(userId);
    }
    default:
        return parseErrors(responseCode, QString("unknown response."));
    }
}


QSharedPointer<ErrorResponse> PacketParser::parseErrors(int code, const QString &description){
    return QSharedPointer<ErrorResponse>::create(code, description);
}


QSharedPointer<LoginResponse> PacketParser::parseLogin(int id){
    return QSharedPointer<LoginResponse>::create(id);
}


QSharedPointer<RegisterResponse> PacketParser::parseRegister(){
    return QSharedPointer<RegisterResponse>::create();
}

