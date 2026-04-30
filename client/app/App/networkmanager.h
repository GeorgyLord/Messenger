#ifndef NETWORKMANAGER_H
#define NETWORKMANAGER_H

#include <QObject>
#include <QTcpSocket>
#include <QTextStream>
#include <QTimer>
#include "packetparser.h"

struct UserInfo {
    int uid;
    QString username;
    QString description;
};

//Q_DECLARE_METATYPE(UserInfo)
//Q_DECLARE_METATYPE(QList<UserInfo>)

class NetworkManager : public QObject
{
    Q_OBJECT
public:
    explicit NetworkManager(QObject *parent = nullptr);
    ~NetworkManager() {
        qDebug() << "NetworkManager уничтожен";
    }
    Q_INVOKABLE void connectToServer(const QString &host, qint32 port);
    void disconnectFromServer();
    Q_INVOKABLE void sendRegister( const QString &username, const QString &password, const QString &description);
    Q_INVOKABLE void sendLogin(const QString &username, const QString &password);
    Q_INVOKABLE void sendUnreg();
    Q_INVOKABLE void sendExit();
    Q_INVOKABLE void sendFindUser(const QString &username);
    Q_INVOKABLE void sendStatusUser(int userID);
    Q_INVOKABLE void sendStatusMess(int messID);
    Q_INVOKABLE void sendMess(int userID, const QString &text);
    bool getState();

    // Геттеры
    Q_INVOKABLE int getCurrentUserId() const { return m_current_user_id; }
    Q_INVOKABLE QString getCurrentUsername() const { return m_current_username; }


    Q_INVOKABLE void testFindUserResponse();
    void simulateLogin(int userId, const QString &username);
    void simulateLoginSuccess();
    void simulateIncomingMessage(int messId, const QString &senderName, int id_user, const QString &text);

signals:
    void loginResponse(int userID, const QString &message);
    void registerResponse(const QString &message);
    void unregResponse(int code, const QString &message);
    void exitResponse(int code, const QString &message);
    void statusUserResponse(int code, const QString &message, int userID);
    void statusMessResponse(int code, const QString &message, int messID);
    void fileShareResponse(int code, const QString &message, int fileID);
    void fileDelResponse(int code, const QString &message, int fileID);
    void historyResponse(int code, const QString &message, const QList<Message> &messages);
    void errorResponse(int code, const QString &message);
    //void receivedMess(const QString &senderName, const QString &text);
    // void findUserResponse(const QList<int> uid);
    //void findUserListReceived(const QList<UserInfo> &users);
    void findUserListReceived(const QVariantList &users);
    void waitingResponseTimeout();
    void simulateRawResponse(const QString &rawResponse);
    void updataListUsers();
    int findUserIdByUsername(const QVariantList &usersList, const QString &targetUsername);

private slots:
    void onReadyRead();
    void onDisconnected();
    void onConnected();
    void onError();
    void onTimeout();

private:
    QTcpSocket *socket = nullptr;
    bool is_connected;
    QTimer *responseWaitingTimer;
    void sendText(const QString &massege);
    void emitResponseSignals(QSharedPointer<Response> response);
    void emitCommandSignals(const QVariant& command);

    // НАСТРОЙКИ ПОЛЬЗОВАТЕЛЯ
    int m_current_user_id = -1;
    QString m_current_username;
    QString description;
};

#endif // NETWORKMANAGER_H

