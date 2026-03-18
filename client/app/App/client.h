#ifndef CLIENT_H
#define CLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QTextStream>
#include <QTimer>

class Client : public QObject
{
    Q_OBJECT
public:
    explicit Client(QObject *parent = nullptr);
    void connectToServer(const QString &host, qint32 port);
    void disconnectFromServer();
    void sendText(const QString &massege);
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

#endif // CLIENT_H
