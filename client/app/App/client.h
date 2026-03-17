#ifndef CLIENT_H
#define CLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QTextStream>

class Client : public QObject
{
    Q_OBJECT
public:
    explicit Client(QObject *parent = nullptr);
    void connectToServer(const QString &host, qint32 port);
    void disconnectFromServer();
    void sendText(const QString &massege);
    void waitMessage(int msec);
    bool getState();

private slots:
    void onReadyRead();

private:
    QTcpSocket *socket = nullptr;
    QTextStream out;
    bool is_connected;

signals:
};

#endif // CLIENT_H
