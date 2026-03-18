#include "client.h"
#include <QDebug>

Client::Client(QObject *parent)
    : QObject{parent},
    socket(new QTcpSocket(this)),
    is_connected(false)
{
    connect(socket, &QTcpSocket::readyRead, this, &Client::onReadyRead);
    connect(socket, &QTcpSocket::disconnected, this, &Client::onDisconnected);
    connect(socket, &QTcpSocket::errorOccurred, this, &Client::onError);
    connect(socket, &QTcpSocket::connected, this, &Client::onConnected);
}

bool Client::getState(){
    return is_connected;
}

void Client::connectToServer(const QString &host, qint32 port) {
    if (!is_connected) {
        socket->connectToHost(host, port);
    } else {
        qDebug() << "вы уже подключены.";
    }
}

void Client::disconnectFromServer(){
    if (is_connected) {
        socket->disconnectFromHost();
    } else {
        qDebug() << "вы не подключены к серверу.";
    }
}

void Client::sendText(const QString &message){
    if (is_connected) {
        qint64 bytesWritten = socket->write(message.toUtf8());
        if (bytesWritten == -1) {
            qDebug() << "ошибка отправки.";
        } else {
            socket->flush();
            qDebug() << "запрос отправлен:" << message;
        }
    } else {
        qDebug() << "ошибка соединения.";
    }
}

void Client::onReadyRead(){
    while (socket->bytesAvailable() > 0) {
        QByteArray data = socket->readAll();
        QString response = QString::fromUtf8(data);
        qDebug() << "получен ответ от сервера:" << response;

        // здесь можно обработать ответ, например, отправить сигнал в QML
    }
}

void Client::onDisconnected(){
    qDebug() << "вы отключились от сервевра.";
    is_connected = false;
}

void Client::onConnected(){
    qDebug() << "вы успешно поключились к серверу.";
    is_connected = true;
}

void Client::onError(){
    qDebug() << "ошибка соединения." << socket->errorString();
}
