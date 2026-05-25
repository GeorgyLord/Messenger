// Copyright 2026 BlueBird Team

#ifndef CLIENT_APP_APP_RESPONSES_H_
#define CLIENT_APP_APP_RESPONSES_H_

#include <messagemodel.h>

#include <QString>

struct User {
  int uid;
  QString username;
  QString description;
  User() = default;
  User(int uid, QString username, QString description)
      : uid(uid), username(username), description(description) {}
};

struct FileInfo {
  int messId;
  QString fileName;
  qint64 size;
  FileInfo() = default;
  FileInfo(int messId, QString fileName, qint64 size)
      : messId(messId), fileName(fileName), size(size) {}
};

struct Response {
 public:
  bool isError;
  int code;
  QString message;
  Response(bool isErr, int code, const QString& message)
      : isError(isErr), code(code), message(message) {}
  virtual ~Response() = default;
};

struct LoginResponse : public Response {
  int userID;
  explicit LoginResponse(int uid)
      : Response(false, 230, "logged in"), userID(uid) {}
};

struct RegisterResponse : public Response {
  RegisterResponse() : Response(false, 201, "Created") {}
};

struct UnregResponse : public Response {
  UnregResponse() : Response(false, 204, "No content") {}
};

struct ExitResponse : public Response {
  ExitResponse() : Response(false, 221, "Successful exit") {}
};

struct StatusUserResponse : public Response {
  int userID;
  bool isOnline;
  StatusUserResponse(int uid, bool isOnline)
      : Response(false, 200, isOnline ? "online" : "offline"),
        userID(uid),
        isOnline(isOnline) {}
};

struct FileShareResponse : public Response {
  int fileID;
  explicit FileShareResponse(int fid)
      : Response(false, 201, "shared"), fileID(fid) {}
};

struct FileDelResponse : public Response {
  int fileID;
  explicit FileDelResponse(int fid)
      : Response(false, 204, "removed"), fileID(fid) {}
};

struct HistoryResponse : public Response {
  QList<Message> messages;
  HistoryResponse()
      : Response(false, 226, "List of messages has been received") {}
};

struct FindUserResponse : public Response {
  QList<User> users;
  FindUserResponse()
      : Response(false, 226, "List of users has been received") {}
};

struct ErrorResponse : public Response {
  ErrorResponse(int code, const QString& err) : Response(true, code, err) {}
};

struct StatusIdMessResponse : public Response {
  int messID;
  int status;
  StatusIdMessResponse(const QString& statusText, int mid, int statusVal)
      : Response(false, 200, statusText), messID(mid), status(statusVal) {}
  StatusIdMessResponse(int code, const QString& statusText, int mid,
                       int statusVal)
      : Response(false, code, statusText), messID(mid), status(statusVal) {}
};

#endif  // CLIENT_APP_APP_RESPONSES_H_
