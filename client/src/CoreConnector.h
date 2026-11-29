// Copyright 2026 BlueBird Team

#ifndef CLIENT_APP_APP_CORECONNECTOR_H_
#define CLIENT_APP_APP_CORECONNECTOR_H_

#include <QObject>

class NetworkManager;
class MessageModel;

class CoreConnector : public QObject {
  Q_OBJECT
  Q_PROPERTY(bool isConnected READ isConnected NOTIFY connectionStatusChanged)
  Q_PROPERTY(QString lastError READ lastError NOTIFY errorOccurred)

 public:
  explicit CoreConnector(QObject *parent = nullptr);

  void setNetworkManager(NetworkManager *nm);
  void setMessageModel(MessageModel *mm);

  Q_INVOKABLE void login(const QString &username, const QString &password);
  Q_INVOKABLE void logout();

  Q_INVOKABLE bool isLoggedIn() const {
    return m_isLoggedIn;
  }

  bool isConnected() const {
    return m_isConnected;
  }

  QString lastError() const {
    return m_lastError;
  }

 private:
  bool m_isConnected;
  bool m_isLoggedIn;
  QString m_lastError;
  QString m_currentUser;
  NetworkManager *m_networkManager = nullptr;
  MessageModel *m_messageModel = nullptr;
  int m_currentUserID;

 private slots:
  void onLoginResponse(int userID, const QString &message);
  void onMessageReceived(const QString &sender, const QString &text);

 signals:
  void loginSuccess();
  void loginFailed(const QString &error);
  void connectionStatusChanged();
  void errorOccurred(const QString &error);
};

#endif  // CLIENT_APP_APP_CORECONNECTOR_H_
