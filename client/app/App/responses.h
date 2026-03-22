#ifndef RESPONSE_H
#define RESPONSE_H

#include <QString>

struct Response
{
public:
    bool isError;
    int code;
    QString message;

    Response(bool isErr, int code, const QString& message): isError(isErr), code(code), message(message) {}
    virtual ~Response() = default;
};

struct LoginResponse : public Response {
    int userID;
    LoginResponse(int uid) : Response(false, 230, "logged in"), userID(uid) {}
};

struct RegisterResponse : public Response {
    RegisterResponse() : Response(false, 201, "Created") {}
};

struct ErrorResponse : public Response {
    ErrorResponse(int code, const QString& err) : Response(true, code, err) {}
};

#endif // RESPONSE_H
