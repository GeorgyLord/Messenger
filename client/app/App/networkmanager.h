#ifndef NETWORKMANAGER_H
#define NETWORKMANAGER_H

#include <QObject>
#include <QTcpSocket>
#include <QTextStream>
#include <QTimer>
#include "packetparser.h"

class NetworkManager : public QObject
{
    Q_OBJECT
public:
    explicit NetworkManager(QObject *parent = nullptr);
    Q_INVOKABLE void connectToServer(const QString &host, qint32 port);
    void disconnectFromServer();
    //void sendText(const QString &massege);
    Q_INVOKABLE void sendRegister( const QString &username, const QString &password, const QString &description);
    Q_INVOKABLE void sendLogin(const QString &username, const QString &password);
    bool getState();

signals:
    void loginResponse(int userID, const QString &message);
    void registerResponse(const QString &message);
    void errorResponse(int code, const QString &message);
    void waitingResponseTimeout();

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
};

#endif // NETWORKMANAGER_H


