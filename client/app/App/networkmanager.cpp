#include "networkmanager.h"
#include <QDebug>

NetworkManager::NetworkManager(QObject *parent)
    : QObject{parent},
    socket(new QTcpSocket(this)),
    responseWaitingTimer(new QTimer(this)),
    is_connected(false)
{
    responseWaitingTimer->setSingleShot(true);
    connect(socket, &QTcpSocket::readyRead, this, &NetworkManager::onReadyRead);
    connect(socket, &QTcpSocket::disconnected, this, &NetworkManager::onDisconnected);
    connect(socket, &QTcpSocket::errorOccurred, this, &NetworkManager::onError);
    connect(socket, &QTcpSocket::connected, this, &NetworkManager::onConnected);
    connect(responseWaitingTimer, &QTimer::timeout, this, &NetworkManager::onTimeout);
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
        if (paresedResponse->code != 0) {
            emitResponseSignals(paresedResponse);
        }
    }
}

void NetworkManager::emitResponseSignals(QSharedPointer<Response> response){
    if (response->isError){
        QSharedPointer<ErrorResponse> errorResp = response.staticCast<ErrorResponse>();
        emit errorResponse(errorResp->code, errorResp->message);
    } else {
        if (response->message == "Created") {
            QSharedPointer<RegisterResponse> registerResp = response.staticCast<RegisterResponse>();
            emit registerResponse(registerResp->message);
        }
        if (response->message == "logged in") {
            QSharedPointer<LoginResponse> loginResp = response.staticCast<LoginResponse>();
            emit loginResponse(loginResp->userID, loginResp->message);
        }
        if (response->message == "No content") {
            QSharedPointer<UnregResponse> unregResp = response.staticCast<UnregResponse>();
            qDebug() << unregResp->code << ": " << unregResp->message;
        }
        if (response->message == "Successful exit") {
            QSharedPointer<ExitResponse> exitResp = response.staticCast<ExitResponse>();
            qDebug() << exitResp->code << ": " << exitResp->message;
        }
        if (response->message == "online" || response->message == "offline") {
            QSharedPointer<StatusUserResponse> userStatusResp = response.staticCast<StatusUserResponse>();
            qDebug() << userStatusResp->code << ": " << userStatusResp->message << " userID=" << userStatusResp->userID;
        }
        if (response->message == "delivered") {
            QSharedPointer<StatusMessResponse> messStatusResp =  response.staticCast<StatusMessResponse>();
            qDebug() << messStatusResp->code << ": " << messStatusResp->message << " messID=" << messStatusResp->messID;
        }
        if (response->message == "shared") {
            QSharedPointer<FileShareResponse> shareFileResp = response.staticCast<FileShareResponse>();
            qDebug() << shareFileResp->code << ": " << shareFileResp->message << "fileID=" << shareFileResp->fileID;
        }
        if (response->message == "removed") {
            QSharedPointer<FileDelResponse> delFileResp = response.staticCast<FileDelResponse>();
            qDebug() << delFileResp->code << ": " << delFileResp->message << "fileID=" << delFileResp->fileID;
        }
        if (response->message == "List of messages has been received") {
            QSharedPointer<HistoryResponse> historyResp = response.staticCast<HistoryResponse>();
            qDebug() << historyResp->code << ": " << historyResp->message;
            for (const Message& mess: historyResp->messages) {
                qDebug() << mess.dbId << ' ' << mess.timestamp << ' ' << mess.sender << ' ' << mess.status;
            }
        }
    }
}

void NetworkManager::sendRegister( const QString &username, const QString &password, const QString &description){
    QString message = "register\t" + username + "\t" + password + "\t" + description;
    responseWaitingTimer->start(5000);
    return sendText(message);
}

void NetworkManager::sendLogin(const QString &username, const QString &password){
    QString message = "login\t" + username + "\t" + password;
    responseWaitingTimer->start(5000);
    return sendText(message);
}

void NetworkManager::onDisconnected(){
    qDebug() << "вы отключились от сервевра.";
    is_connected = false;
    responseWaitingTimer->stop();
}

void NetworkManager::onConnected(){
    qDebug() << "вы успешно поключились к серверу.";
    is_connected = true;
}

void NetworkManager::onTimeout(){
    qDebug() << "мы не дождались ответа от сервера";
    emit waitingResponseTimeout();
}

void NetworkManager::onError(){
    qDebug() << "ошибка соединения." << socket->errorString();
    responseWaitingTimer->stop();
}
