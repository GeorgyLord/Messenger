#include "client.h"
#include <QDebug>

Client::Client(QObject *parent)
    : QObject{parent},
    socket(new QTcpSocket(this)),
    is_connected(false),
    timeoutTimer(new QTimer(this))
{
    // Правильное подключение сигнала
    connect(socket, &QTcpSocket::readyRead, this, &Client::onReadyRead);
    connect(socket, &QTcpSocket::disconnected, this, &Client::checkForDisconnect);

    timeoutTimer->setSingleShot(true);
    timeoutTimer->setInterval(5000); // 5 секунд таймаут
}

bool Client::getState(){
    return is_connected;
}

void Client::connectToServer(const QString &host, qint32 port) {
    if (!is_connected) {
        socket->connectToHost(host, port);
        if (socket->waitForConnected(3000)) {
            is_connected = true;
            qDebug() << "соединение установлено.";
        } else {
            qDebug() << "не получилось установить соединение.";
        }
    }
}

void Client::disconnectFromServer(){
    if (is_connected) {
        socket->disconnectFromHost();
        is_connected = false;
        qDebug() << "соединение прервано.";
    }
}

void Client::sendText(const QString &message){
    if (is_connected) {
        currentMessage = message;
        qint64 bytesWritten = socket->write(message.toUtf8()); // Добавляем \n для сервера на C
        if (bytesWritten == -1) {
            qDebug() << "ошибка отправки.";
        } else {
            socket->flush();
            qDebug() << "запрос отправлен:" << message;

            // Запускаем таймер для проверки таймаута
            timeoutTimer->start();
        }
    } else {
        qDebug() << "ошибка соединения.";
    }
}

void Client::onReadyRead(){
    // Останавливаем таймер, так как получили данные
    timeoutTimer->stop();

    // Читаем все доступные данные
    while (socket->bytesAvailable() > 0) {
        QByteArray data = socket->readAll();
        QString response = QString::fromUtf8(data);
        qDebug() << "получен ответ от сервера:" << response;

        // Здесь вы можете обработать ответ
        // Например, отправить сигнал в QML
    }

    // Если сервер должен прислать еще данные, можно снова запустить таймер
    // timeoutTimer->start();
}

void Client::checkForDisconnect(){
    qDebug() << "сервер разорвал соединение";
    is_connected = false;
}
