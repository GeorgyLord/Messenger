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
    void checkForDisconnect();

private:
    QTcpSocket *socket = nullptr;
    QTextStream out;
    bool is_connected;
    QString currentMessage;
    QTimer *timeoutTimer;
};

#endif // CLIENT_H
