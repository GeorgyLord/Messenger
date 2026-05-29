// Copyright 2026 BlueBird Team

#ifndef CLIENT_APP_APP_NETWORKMANAGER_H_
#define CLIENT_APP_APP_NETWORKMANAGER_H_

#include <winsock2.h>

#include <QDebug>
#include <QDir>
#include <QFile>
#include <QObject>
#include <QQueue>
#include <QTcpSocket>
#include <QTemporaryFile>
#include <QTextStream>
#include <QTimer>
#include <QFuture>
#include <QFutureWatcher>
#include <QStandardPaths>
#include <QThreadPool>
#include <QtConcurrent/QtConcurrent>

#include "filemanager.h" // NOLINT
#include "packetparser.h" // NOLINT

class FileManager;

struct UserInfo {
  int uid;
  QString username;
  QString description;
};

struct SendingMessFile {
  int userId;
  QString text;
  QString fileName;
  qint64 fileSize;
  SendingMessFile(int uid, QString text, QString fName, qint64 fSize)
      : userId(uid), text(text), fileName(fName), fileSize(fSize) {}
};

// Q_DECLARE_METATYPE(UserInfo)
// Q_DECLARE_METATYPE(QList<UserInfo>)

class NetworkManager : public QObject {
  Q_OBJECT

 public:
  enum connectionState {
    Connecting,
    Connected,
    Disconnecting,
    Disconnected,
    Error
  };
  enum ReadingFileState {
    NotFile,
    ReadyForReading,
    ReadingFile,
    ReadingStoped,
  };

  Q_ENUM(connectionState)
  Q_ENUM(ReadingFileState)
  explicit NetworkManager(QObject* parent = nullptr);
  ~NetworkManager();
  Q_INVOKABLE void connectToServer(const QString& host, qint32 port);
  void disconnectFromServer();
  Q_INVOKABLE void sendRegister(const QString& username,
                                const QString& password,
                                const QString& description);
  Q_INVOKABLE void sendLogin(const QString& username, const QString& password);
  Q_INVOKABLE void sendUnreg();
  Q_INVOKABLE void sendExit();
  Q_INVOKABLE void sendFindUser(const QString& username);
  Q_INVOKABLE void sendStatusUser(int userID);
  Q_INVOKABLE void sendStatusMess(int messID);
  Q_INVOKABLE void sendMess(int userID, const QString& text);
  Q_INVOKABLE void sendMessFile(int userID, const QString& text,
                                const QString& path);
  Q_INVOKABLE void download(const QString& fileName, const QString& path);
  Q_INVOKABLE void stopReadingFile();
  Q_INVOKABLE void continueReadingFile();
  Q_INVOKABLE bool getState();
  Q_INVOKABLE QString getDownloadFolder();
  Q_INVOKABLE void testFindUserResponse();

  // Геттеры
  Q_INVOKABLE int getCurrentUserId() const { return m_current_user_id; }
  Q_INVOKABLE QString getCurrentUsername() const { return m_current_username; }

  void simulateLogin(int userId, const QString& username);
  void simulateLoginSuccess();
  void simulateIncomingMessage(int messId, const QString& senderName,
                               int id_user, const QString& text);
  void setFileManager(FileManager* fm);
  QString m_currentSendingPath;

 signals:
  void loginResponse(int userID, const QString& message);
  void registerResponse(const QString& message);
  void unregResponse(int code, const QString& message);
  void exitResponse(int code, const QString& message);
  void statusUserResponse(int code, const QString& message, int userID);
  void statusMessResponse(int code, const QString& message, int messID);
  void fileShareResponse(int code, const QString& message, int fileID);
  void fileDelResponse(int code, const QString& message, int fileID);
  void historyResponse(int code, const QString& message,
                       const QList<Message>& messages);
  void errorResponse(int code, const QString& message);
  // void receivedMess(const QString &senderName, const QString &text);
  //  void findUserResponse(const QList<int> uid);
  // void findUserListReceived(const QList<UserInfo> &users);
  void receivedFileInfo(int messid, const QString& senderName, int userId,
                        const QString& text, const QString& fileName,
                        qint64 fileSize);
  void fileLoaded(const QString& fileName, qint64 fileSize);
  void findUserListReceived(const QVariantList& users);
  void waitingResponseTimeout();
  void simulateRawResponse(const QString& rawResponse);
  void updataListUsers();
  int findUserIdByUsername(const QVariantList& usersList,
                           const QString& targetUsername);
  void loginSuccess();
  void connecting();
  void connected();
  void disconnecting();
  void disconnected(
      bool serverWentDown);  // если аргумент true значит сервер сам отключился
  void errorOccured(const QString& description);
  void stateChanged(const QString& state);
  void progress(double procent);
  void sendingFinished();
  void fileDownloaded();

 private slots:
  void onFirstReadyRead();
  void onFirstDisconnected();
  void onFirstConnected();
  void onFirstError();
  void onSecondReadyRead();
  void onSecondDisconnected();
  void onSecondConnected();
  void onSecondError();
  void onSecondBytesWritten();
  void onWaitingResponseTimeout();
  void onWaitingConnectTimeout();
  void onWaitingDisconnectTimeout();

 private:
  connectionState state = Disconnected;
  ReadingFileState readingFileState = NotFile;
  QTcpSocket* socketForCommandsAndReceives = nullptr;
  QTcpSocket* socketForData = nullptr;
  QByteArray bufferForCommands;
  bool is_connected;
  bool firstConnected = false;
  bool secondConnected = false;
  QTimer* responseWaitingTimer;
  QTimer* waitingConnectTimer;
  QTimer* waitingDisconnectTimer;
  QQueue<QSharedPointer<MessFile>> awaitngFilesInfo;
  // QList<QFile*> sendingFiles;
  QFile* sendingFile = nullptr;
  SendingMessFile* sendingFileInfo = nullptr;
  qint64 bytesSent = 0;
  QFile* temporaryFile;
  int readingFileId = -1;
  qint64 bytesRead = 0;
  QFutureWatcher<bool>* downloadWatcher = nullptr;
  void checkAwaitingFiles();
  void processingFile();
  void sendChunk();
  void setState(connectionState newState);
  void abortConnection();
  void checkConnected();
  void checkDisconnected();
  void sendText(const QString& massege);
  void sendFile(const QString& path);
  void sendFileInfo();
  void emitResponseSignals(QSharedPointer<Response> response);
  void emitCommandSignals(const QVariant& command);
  void forceRstDisconnect(QTcpSocket* socket);

  // НАСТРОЙКИ ПОЛЬЗОВАТЕЛЯ
  int m_current_user_id = -1;
  QString m_current_username;
  QString description;
  FileManager* m_fileManager = nullptr;
  // QString m_path_sending_file =
};

#endif  // CLIENT_APP_APP_NETWORKMANAGER_H_
