#ifndef NETWORKMANAGER_H
#define NETWORKMANAGER_H

#include <QObject>
#include <QTcpSocket>
#include <QTextStream>
#include <QTimer>

class NetworkManager : public QObject
{
    Q_OBJECT
public:
    explicit NetworkManager(QObject *parent = nullptr);
    Q_INVOKABLE void connectToServer(const QString &host, qint32 port);
    void disconnectFromServer();
    void sendText(const QString &massege);
    Q_INVOKABLE void sendRegister( const QString &username, const QString &password, const QString &description);
    Q_INVOKABLE void sendLogin(const QString &username, const QString &password);
    bool getState();

private slots:
    void onReadyRead();
    void onDisconnected();
    void onConnected();
    void onError();

private:
    QTcpSocket *socket = nullptr;
    bool is_connected;
};

#endif // NETWORKMANAGER_H


