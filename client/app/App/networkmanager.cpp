#include "networkmanager.h"
#include "packetparser.h"
#include <QDebug>

NetworkManager::NetworkManager(QObject *parent)
    : QObject{parent},
    socket(new QTcpSocket(this)),
    is_connected(false)
{
    connect(socket, &QTcpSocket::readyRead, this, &NetworkManager::onReadyRead);
    connect(socket, &QTcpSocket::disconnected, this, &NetworkManager::onDisconnected);
    connect(socket, &QTcpSocket::errorOccurred, this, &NetworkManager::onError);
    connect(socket, &QTcpSocket::connected, this, &NetworkManager::onConnected);
}

bool NetworkManager::getState(){
    return is_connected;
}

void NetworkManager::connectToServer(const QString &host, qint32 port) {
    if (!is_connected) {
        socket->connectToHost(host, port);
    } else {
        qDebug() << "вы уже подключены.";
    }
}

void NetworkManager::disconnectFromServer(){
    if (is_connected) {
        socket->disconnectFromHost();
    } else {
        qDebug() << "вы не подключены к серверу.";
    }
}

void NetworkManager::sendText(const QString &message){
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

void NetworkManager::onReadyRead(){
    while (socket->bytesAvailable() > 0) {
        QByteArray data = socket->readAll();
        QString response = QString::fromUtf8(data);
        qDebug() << response;
        QSharedPointer<Response> paresedResponse = PacketParser::parseCode(response);
        qDebug() << "код:" << paresedResponse->code;
        if (paresedResponse->isError) {
            qDebug() << "Ошибочный код";
        } else {
            qDebug() << paresedResponse->message;
            if (auto paresedLoginResponse = paresedResponse.dynamicCast<LoginResponse>()) {
                qDebug() << "userID:" << paresedLoginResponse->userID;
            }
        }
        // здесь можно обработать ответ, например, отправить сигнал в QML
    }
}

void NetworkManager::sendRegister( const QString &username, const QString &password, const QString &description){
    QString message = "register\t" + username + "\t" + password + "\t" + description;
    return sendText(message);
}

void NetworkManager::sendLogin(const QString &username, const QString &password){
    QString message = "login\t" + username + "\t" + password;
    return sendText(message);
}

void NetworkManager::onDisconnected(){
    qDebug() << "вы отключились от сервевра.";
    is_connected = false;
}

void NetworkManager::onConnected(){
    qDebug() << "вы успешно поключились к серверу.";
    is_connected = true;
}

void NetworkManager::onError(){
    qDebug() << "ошибка соединения." << socket->errorString();
}
