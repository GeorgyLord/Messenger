#include "client.h"
#include <iostream>

Client::Client(QObject *parent)
    : QObject{parent},
    socket(new QTcpSocket(this)),
    is_connected(false)
{
    connect(socket, &QTcpSocket::readyRead, this, onReadyRead);
}


void Client::connectToServer(const QString &host, qint32 port) {
    if (!is_connected) {
        socket->connectToHost(host, port);
        socket->waitForConnected(3000);
        if (socket->state() == QAbstractSocket::ConnectedState) {
            is_connected = true;
            std::cout << "успешное поделючение";
        }
    }
}

void Client::disconnectFromServer(){
    if (is_connected) {
        socket->disconnectFromHost();
        socket->waitForDisconnected(3000);
        if (socket->state() == QAbstractSocket::UnconnectedState) {
            is_connected = false;
            std::cout << "отключенно от сервера";
        }
    }

}

void Client::sendText(const QString &massege){
    if (is_connected) {
        std::cout << "есть соединеине";
        qint64 bytesWritten = socket->write(massege.toUtf8());
        if (bytesWritten == -1) {
            std::cout << "ошибка отправки сообщения";
        } else {
            socket->flush();
        }
    }
}

void Client::onReadyRead(){
    QByteArray data = socket->readAll();
    QString response = QString::fromUtf8(data);
    std::string output = response.toStdString();
    std::cout << output;

}
