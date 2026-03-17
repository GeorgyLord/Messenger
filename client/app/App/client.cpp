#include "client.h"
#include <QDebug>

Client::Client(QObject *parent)
    : QObject{parent},
    socket(new QTcpSocket(this)),
    is_connected(false)
{
    connect(socket, &QTcpSocket::readyRead, this, onReadyRead);
}

void Client::waitMessage(int msec){
    socket->waitForReadyRead(msec);
}

bool Client::getState(){
    return is_connected;
}

void Client::connectToServer(const QString &host, qint32 port) {
    if (!is_connected) {
        socket->connectToHost(host, port);
        socket->waitForConnected(3000);
        if (socket->state() == QAbstractSocket::ConnectedState) {
            is_connected = true;
            qDebug() << "соединение установлено.";
        } else {
            qDebug() <<"не полчилось установить соединение.";
        }
    }
}

void Client::disconnectFromServer(){
    if (is_connected) {
        socket->disconnectFromHost();
        if (socket->state() == QAbstractSocket::UnconnectedState) {
            is_connected = false;
            qDebug() << "соединение прервано.";
        }
    }

}

void Client::sendText(const QString &massege){
    if (is_connected) {
        qint64 bytesWritten = socket->write(massege.toUtf8());
        if (bytesWritten == -1) {
            qDebug() << "ошибка отправки." << Qt::endl;
        } else {
            socket->flush();
            qDebug() <<"запрос отправлен.";
        }
    } else {
        qDebug() << "ошибка соединения.";
    }
    if (socket->waitForReadyRead(10000)){
        qDebug() << "получен ответ от сервера.";
    } else {
        qDebug() << "сервер не ответил.";
    }

}

void Client::onReadyRead(){
    QByteArray data = socket->readAll();
    QString response = QString::fromUtf8(data);
    qDebug() << "ответ от сервера:" << response;
}
