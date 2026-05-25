// Copyright 2026 BlueBird Team

#ifndef CLIENT_APP_APP_PACKETPARSER_H_
#define CLIENT_APP_APP_PACKETPARSER_H_

#include <QSharedPointer>
#include <QString>
#include <QVariant>

#include "responses.h" // NOLINT

struct MessFile {
  QSharedPointer<const FileInfo> file;
  QSharedPointer<const Message> message;
  MessFile() = default;
  MessFile(QSharedPointer<Message> message, QSharedPointer<FileInfo> fileInfo)
      : file(fileInfo), message(message) {}
};

class PacketParser {
 public:
  static bool isResponse(const QByteArray& data);
  static QSharedPointer<Response> parseCode(const QByteArray& data);
  static QSharedPointer<ErrorResponse> parseErrors(int code,
                                                   const QString& description);
  static QSharedPointer<LoginResponse> parseLogin(const QString& message);
  static QSharedPointer<RegisterResponse> parseRegister();
  static QSharedPointer<UnregResponse> parseUnreg();
  static QSharedPointer<ExitResponse> parseExit();
  static QSharedPointer<StatusUserResponse> parseStatusUser(
      const QString& message);
  static QSharedPointer<StatusIdMessResponse> parseStatusMess(
      const QString& message, bool isDelivered);
  static QSharedPointer<FileShareResponse> parseFileShare(
      const QString& message);
  static QSharedPointer<FileDelResponse> parseFileDel(const QString& message);
  static QSharedPointer<HistoryResponse> parseHistory(const QStringList& data);
  static QSharedPointer<FindUserResponse> parseFindUser(
      const QStringList& data);
  static QVariant parseReceivedCommand(const QByteArray& data);
  static QSharedPointer<Message> parseReceivedMessage(const QString& data);
  static QSharedPointer<MessFile> parseReceivedFile(const QString& data);
  NetworkManager* m_networkManager = nullptr;
  void set_networkManager(NetworkManager* nm);
  static int parseIdFromMessage(const QString& message);
  // void setDatabaseManager(DatabaseManager* db);

 private:
  // DatabaseManager* m_dbManager = nullptr;
};

Q_DECLARE_METATYPE(MessFile)
Q_DECLARE_METATYPE(QSharedPointer<MessFile>)

#endif  // CLIENT_APP_APP_PACKETPARSER_H_
