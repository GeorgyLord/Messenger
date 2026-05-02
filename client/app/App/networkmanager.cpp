#include "networkmanager.h"
#include <QDebug>
#include "sessionmanager.h"
#include "databasemanager.h"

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

NetworkManager::~NetworkManager(){
    qDebug() << "[NM] Начинаю удаление NetworkManager";
    disconnectFromServer();
}

bool NetworkManager::getState(){
    // return true;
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
    qDebug() << "[NM] Отключение от сервера";
    if (is_connected) {
        sendText("exit");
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
        if (PacketParser::isResponse(data)) {
            QSharedPointer<Response> paresedResponse = PacketParser::parseCode(data);
            emitResponseSignals(paresedResponse);
        } else {
            QVariant command = PacketParser::parseReceivedCommand(data);
            emitCommandSignals(command);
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
            m_current_user_id = loginResp->userID;
            SessionManager::instance()->login(loginResp->userID, m_current_username);
            qDebug() << "Успешный вход. user_id ="<< m_current_user_id << "username ="<<m_current_username;
            qDebug() << SessionManager::instance()->username();
            DatabaseManager::instance()->updatePartners();
            emit loginResponse(loginResp->userID, loginResp->message);
        }
        if (response->message == "No content") {
            QSharedPointer<UnregResponse> unregResp = response.staticCast<UnregResponse>();
            emit unregResponse(unregResp->code, unregResp->message);        }
        if (response->message == "Successful exit") {
            QSharedPointer<ExitResponse> exitResp = response.staticCast<ExitResponse>();
            emit exitResponse(exitResp->code, exitResp->message);
        }
        if (response->message == "online" || response->message == "offline") {
            QSharedPointer<StatusUserResponse> userStatusResp = response.staticCast<StatusUserResponse>();
            emit statusUserResponse(userStatusResp->code, userStatusResp->message, userStatusResp->userID);
        }
        if (response->message == "delivered" || response->message == "awaiting") {
            QSharedPointer<StatusIdMessResponse> messStatusResp =  response.staticCast<StatusIdMessResponse>();
            int status_message = 0;
            if (response->message == "delivered"){
                status_message = 1;
            }
            DatabaseManager::instance()->assignServerId(messStatusResp->messID, status_message);
            emit statusMessResponse(messStatusResp->code, messStatusResp->message, messStatusResp->messID);
        }
        if (response->message == "shared") {
            QSharedPointer<FileShareResponse> shareFileResp = response.staticCast<FileShareResponse>();
            emit fileShareResponse(shareFileResp->code, shareFileResp->message, shareFileResp->fileID);
        }
        if (response->message == "removed") {
            QSharedPointer<FileDelResponse> delFileResp = response.staticCast<FileDelResponse>();
            emit fileDelResponse(delFileResp->code, delFileResp->message, delFileResp->fileID);
        }
        if (response->message == "List of messages has been received") {
            QSharedPointer<HistoryResponse> historyResp = response.staticCast<HistoryResponse>();
            emit historyResponse(historyResp->code, historyResp->message, historyResp->messages);
        }
        if (response->message == "List of users has been received") {
            // qDebug() << "33333!!!!!!!";
            // QSharedPointer<FindUserResponse> findUserResp = response.staticCast<FindUserResponse>();
            // QList<int> uides;
            // for (const auto &user : findUserResp->users) {
            //     uides.append(user.uid);
            // }
            // emit findUserResponse(uides);
            QSharedPointer<FindUserResponse> findUserResp = response.staticCast<FindUserResponse>();
            QVariantList usersList;
            for (const auto &user : findUserResp->users) {
                if (user.username == m_current_username) {
                    continue;
                }

                QVariantMap userMap;
                userMap["uid"] = user.uid;
                userMap["username"] = user.username;
                userMap["description"] = user.description;
                usersList.append(userMap);
            }
            //updataListUsers(usersList);

            emit findUserListReceived(usersList);
        }
    }
}

// void NetworkManager::updataListUsers(const QVariantList &usersList){
//     int userId = findUserIdByUsername(usersList, "User1");
//     if (userId != -1) {
//         qDebug() << "Найден ID пользователя:" << userId;
//     } else {
//         qDebug() << "Пользователь не найден";
//     }
// }

// int NetworkManager::findUserIdByUsername(const QVariantList &usersList, const QString &targetUsername) {
//     for (const QVariant &userVariant : usersList) {
//         QVariantMap userMap = userVariant.toMap();
//         if (userMap["username"].toString() == targetUsername) {
//             return userMap["uid"].toInt();
//         }
//     }
//     return -1;
// }

void NetworkManager::emitCommandSignals(const QVariant &command){
    if (command.canConvert<QSharedPointer<Message>>()) {
        QSharedPointer<Message> message = command.value<QSharedPointer<Message>>();
        //qDebug() << "Получено сообщение: "<<message;
        if (message) { // Проверка на нулевой указатель
            qDebug() << "========== НОВОЕ СООБЩЕНИЕ ==========";
            qDebug() << "ID отправителя:  " << message->id_sender;
            qDebug() << "Имя отправителя: " << message->sender;
            qDebug() << "Текст:           " << message->text;
            qDebug() << "ID получателя:   " << message->id_recipient;
            qDebug() << "Имя получателя:  " << message->recipient;
            qDebug() << "Время:           " << message->timestamp.toString("yyyy-MM-dd HH:mm:ss");
            qDebug() << "Статус:          " << message->status;
            qDebug() << "Id:              " << message->id;
            qDebug() << "=====================================";
            //DatabaseManager::saveMessage(message->id,)
            DatabaseManager::addUser(message->id_sender, message->sender, "", 0, 0);
            message->recipient = SessionManager::instance()->username();
            int current_chat_id = DatabaseManager::instance()->getChatIdByUsernames(message->sender, message->recipient);
            if (current_chat_id == -1){
                current_chat_id = DatabaseManager::instance()->createChat(message->sender);
            }

            qDebug() << "[NM] Сохранение сообщения. Отправитель:" << message->sender << "Получатель:" << message->recipient;
            DatabaseManager::instance()->saveMessage(message->id,
                                        current_chat_id,
                                        message->text,
                                        message->sender,
                                        message->recipient,
                                        1,
                                        QDateTime::currentDateTime().toSecsSinceEpoch());

            //emit receivedMess(message->sender, message->text);
        }
    }
}

void NetworkManager::simulateIncomingMessage(int messId, const QString &senderName, int id_user, const QString &text) {
    qDebug() << "[SIMULATION] Входящее сообщение от сервера...";

    QString rawMessage = QString("MESS\t%1\t%2\t%3\t%4")
                             .arg(messId)
                             .arg(senderName)
                             .arg(id_user)
                             .arg(text);

    QByteArray data = rawMessage.toUtf8();

    if (!PacketParser::isResponse(data)) {
        QVariant command = PacketParser::parseReceivedCommand(data);
        emitCommandSignals(command);
    }
}


void NetworkManager::sendRegister( const QString &username, const QString &password, const QString &description){
    QString message = "register\t" + username + "\t" + password + "\t" + description;
    responseWaitingTimer->start(5000);
    return sendText(message);
}

void NetworkManager::sendLogin(const QString &username, const QString &password){
    qDebug() << "[NetworkManager] Отправка логина пользователя";
    m_current_username = username;
    QString message = "login\t" + username + "\t" + password;
    responseWaitingTimer->start(5000);
    return sendText(message);
}

void NetworkManager::sendUnreg() {
    QString message = "unreg";
    responseWaitingTimer->start(5000);
    return sendText(message);
}

void NetworkManager::sendExit() {
    QString message = "exit";
    responseWaitingTimer->start(5000);
    return sendText(message);
}

void NetworkManager::sendFindUser(const QString &username) {
    QString message = "find_user\t" + username;
    responseWaitingTimer->start(5000);
    return sendText(message);
}

void NetworkManager::sendStatusUser(int userID) {
    QString message = "status_user\t" + QString::number(userID);
    responseWaitingTimer->start(5000);
    return sendText(message);
}

void NetworkManager::sendStatusMess(int messID) {
    QString message = "status_mess\t" + QString::number(messID);
    responseWaitingTimer->start(5000);
    return sendText(message);
}

void NetworkManager::sendMess(int userID, const QString &text) {
    QString message = "mess\t" + QString::number(userID) + "\t" + text;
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

void NetworkManager::testFindUserResponse() {
    qDebug() << "=== Запуск тестового find_user ответа ===";

    QSharedPointer<FindUserResponse> testResponse(new FindUserResponse());

    QList<User> userList;

    User user1;
    user1.uid = 1001;
    user1.username = "User1";
    user1.description = "John Doe - Regular user";
    userList.append(user1);
    testResponse->users.append(user1);

    User user2;
    user2.uid = 2002;
    user2.username = "User2";
    user2.description = "fwrwerwr";
    userList.append(user2);
    testResponse->users.append(user2);

    User user3;
    user3.uid = 3003;
    user3.username = "User3";
    user3.description = "qweqew";
    userList.append(user3);
    testResponse->users.append(user3);


    testResponse->code = 226;
    testResponse->message = "List of users has been received";
    testResponse->isError = false;

    emitResponseSignals(testResponse);
}

void NetworkManager::simulateLogin(int userId, const QString &username)
{
    qDebug() << "[SIMULATION] Имитация входа пользователя:" << username << "с ID:" << userId;
    //m_current_user_id = userId;
    m_current_username = username;
    QString responseString = "230: userID=" + QString::number(userId) + " logged in";
    QSharedPointer<Response> response = PacketParser::parseCode(responseString.toUtf8());
    emitResponseSignals(response);
}

void NetworkManager::simulateLoginSuccess()
{
    simulateLogin(1234, "TestUser");
}
