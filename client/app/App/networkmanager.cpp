#include "networkmanager.h"
#include <QDebug>
#include "sessionmanager.h"
#include "databasemanager.h"
#include <QSqlQuery>
// #include "filemanager.h"
#include "filemanager.h"
// class FileManager;

// #include  "packetparser.h"

NetworkManager::NetworkManager(QObject *parent)
    : QObject{parent},
    socketForCommandsAndReceives(new QTcpSocket(this)),
    socketForData(new QTcpSocket(this)),
    responseWaitingTimer(new QTimer(this)),
    waitingConnectTimer(new QTimer(this)),
    waitingDisconnectTimer(new QTimer(this)),
    is_connected(false)
{
    responseWaitingTimer->setSingleShot(true);
    waitingConnectTimer->setSingleShot(true);
    waitingDisconnectTimer->setSingleShot(true);
    connect(socketForCommandsAndReceives, &QTcpSocket::readyRead, this, &NetworkManager::onFirstReadyRead);
    connect(socketForCommandsAndReceives, &QTcpSocket::disconnected, this, &NetworkManager::onFirstDisconnected);
    connect(socketForCommandsAndReceives, &QTcpSocket::errorOccurred, this, &NetworkManager::onFirstError);
    connect(socketForCommandsAndReceives, &QTcpSocket::connected, this, &NetworkManager::onFirstConnected);
    connect(socketForData, &QTcpSocket::readyRead, this, &NetworkManager::onSecondReadyRead);
    connect(socketForData, &QTcpSocket::disconnected, this, &NetworkManager::onSecondDisconnected);
    connect(socketForData, &QTcpSocket::errorOccurred, this, &NetworkManager::onSecondError);
    connect(socketForData, &QTcpSocket::connected, this, &NetworkManager::onSecondConnected);
    connect(responseWaitingTimer, &QTimer::timeout, this, &NetworkManager::onWaitingResponseTimeout);
    connect(waitingConnectTimer, &QTimer::timeout, this, &NetworkManager::onWaitingConnectTimeout);
    connect(waitingDisconnectTimer, &QTimer::timeout, this, &NetworkManager::onWaitingDisconnectTimeout);
}

NetworkManager::~NetworkManager(){
    qDebug() << "[NM] Начинаю удаление NetworkManager";
    disconnectFromServer();
}

bool NetworkManager::getState(){
    // return true;
    return state == Connected;
}

void NetworkManager::forceRstDisconnect(QTcpSocket * socket) {
    int fd = socket->socketDescriptor();
    if (fd != -1) {
        struct linger so_linger;
        so_linger.l_onoff = 1;
        so_linger.l_linger = 0;
        int result = setsockopt(fd, SOL_SOCKET, SO_LINGER,
                                reinterpret_cast<const char*>(&so_linger),
                                sizeof(so_linger)
                                );
        if (result == SOCKET_ERROR) {
            qWarning() << "ошибка!!!" << WSAGetLastError();
        }
    }
    socket->abort();
}

void NetworkManager::setFileManager(FileManager *fm) {
    m_fileManager = fm;
}

void NetworkManager::setState(connectionState newState){
    if (newState != state) {
        if (newState == Error){
            abortConnection();
            qWarning() << "произошла ошибка с сокетами, принудительное отсоединение от сервера...";
        }
        state = newState;
        emit stateChanged(""); //сделать преобразование с строку из enum
    }
}

void NetworkManager::connectToServer(const QString &host, int portForCommands, int portForData) {
    if (state == Disconnected) {
        socketForCommandsAndReceives->connectToHost(host, portForCommands);
QTimer::singleShot(1, this, [this]() {        socketForData->connectToHost(host, portForData);
});
setState(Connecting);
waitingConnectTimer->start(2000);
        emit connecting();
    } else if (state == Connected){
        emit connected();
        qDebug() << "вы уже подключены.";
    } else if (state == Connecting){
        emit connecting();
        qDebug() << "идет подключение, подождите немного.";
    } else if (state == Disconnecting) {
        emit disconnecting();
        qDebug() << "идет отключение, попробуйте позже.";
    } else{
        emit errorOccured("sockets error state");
        qWarning() << "произошла ошибка, попробуйте позже.";
    }
}

void NetworkManager::disconnectFromServer(){
    qDebug() << "[NM] Отключение от сервера";
    if (state == Connected) {
        sendText("exit");
        setState(Disconnecting);
        forceRstDisconnect(socketForCommandsAndReceives);
        forceRstDisconnect(socketForData);
        waitingDisconnectTimer->start(2000);
        emit disconnecting();
    } else if (state == Disconnected){
        emit disconnected(false);
        qDebug() << "вы уже отключены.";
    } else if (state == Connecting){
        emit connecting();
        qDebug() << "идет подключение, попробуйте позже.";
    } else if (state == Disconnecting) {
        emit disconnecting();
        qDebug() << "идет отключение, подождите немного.";
    } else{
        emit errorOccured("Sockets error state");
        qWarning() << "произошла ошибка, попробуйте позже.";
    }
}

void NetworkManager::sendText(const QString &message){
    if (state == Connected) {
        qint64 bytesWritten = socketForCommandsAndReceives->write(message.toUtf8());
        if (bytesWritten == -1) {
            qDebug() << "ошибка отправки.";
        } else {
            socketForCommandsAndReceives->flush();
            qDebug() << "запрос отправлен:" << message;
        }
    } else if (state == Disconnected){
        qDebug() << "вы отключены.";
    } else if (state == Connecting){
        qDebug() << "идет подключение, попробуйте позже.";
    } else if (state == Disconnecting) {
        qDebug() << "идет отключение, попробуйте позже.";
    } else{
        qWarning() << "произошла ошибка, попробуйте позже.";
    }
}

void NetworkManager::onFirstReadyRead(){
    bufferForCommands.append(socketForCommandsAndReceives->readAll());
    int stopIndex = bufferForCommands.indexOf('\0');
    if (stopIndex != -1) {
        QByteArray data = bufferForCommands.left(stopIndex);
        bufferForCommands.remove(0, stopIndex + 1);
        if (PacketParser::isResponse(data)) {
            QSharedPointer<Response> paresedResponse = PacketParser::parseCode(data);
            emitResponseSignals(paresedResponse);
            responseWaitingTimer->stop();
        } else {
            QVariant command = PacketParser::parseReceivedCommand(data);
            emitCommandSignals(command);
        }
        if (bufferForCommands.contains('\0')) {
            QMetaObject::invokeMethod(this, "onFirstReadyRead", Qt::QueuedConnection);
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
            emit loginSuccess();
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
            bool isOnline = (response->message == "online");
            int userId = userStatusResp->userID;
            QSqlQuery query;
            query.prepare("UPDATE local_users SET is_online = :online WHERE user_id = :id");
            query.bindValue(":online", isOnline ? 1 : 0);
            query.bindValue(":id", userId);
            query.exec();
            QString username = DatabaseManager::instance()->getUsernameById(userId);
            if (!username.isEmpty()) {
                qDebug() << "[NM] Статус обновлен:" << username << (isOnline ? "ONLINE" : "OFFLINE");
                emit DatabaseManager::instance()->userStatusChanged(username, isOnline);
            }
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
    } else if (command.canConvert<QSharedPointer<MessFile>>()) {
        QSharedPointer<MessFile> messFile = command.value<QSharedPointer<MessFile>>();
        qDebug() << "Файл:" << messFile->file->fileName << "(" << messFile->file->size << " байт)";
        DatabaseManager::instance()->addUser(messFile->message->id_sender, messFile->message->sender, "", 0, 0);

        QString myName = SessionManager::instance()->username();
        QString partnerName = messFile->message->sender;

        int current_chat_id = DatabaseManager::instance()->getChatIdByUsernames(myName, partnerName);
        if (current_chat_id == -1) {
            qDebug() << "[NM] Чат с" << partnerName << "не найден. Создаю";
            current_chat_id = DatabaseManager::instance()->createChat(partnerName);
        }

        DatabaseManager::instance()->saveMessage(messFile->message->id,
                                                 current_chat_id,
                                                 messFile->message->text,
                                                 messFile->message->sender,
                                                 messFile->message->recipient,
                                                 1,
                                                 QDateTime::currentDateTime().toSecsSinceEpoch(),
                                                 true,
                                                 getDownloadFolder()+"/"+messFile->file->fileName
                                                 );

        if (readingFileState == NotFile) {
            readingFileState = ReadyForReading;
        }
        awaitngFilesInfo.enqueue(messFile);
        if (readingFileState == ReadyForReading) {
            processingFile();
        }
        qDebug() << "[NM] Начинаем отслеживать файл";
        FileManager::instance()->startTrackFile(messFile->message->id, getDownloadFolder()+"/"+messFile->file->fileName,static_cast<qint64>(messFile->file->size));
        emit receivedFileInfo(messFile->message->id, messFile->message->sender, messFile->message->id_sender, messFile->message->text, messFile->file->fileName, messFile->file->size);
    }
}

void NetworkManager::processingFile() {
    if (readingFileState == ReadyForReading) {
        readingFileState = ReadingFile;
        qDebug() << "чтение файла...";
        readingFileId = awaitngFilesInfo.head()->message->id;
        temporaryFile  =  new QFile(getDownloadFolder() + "/" + awaitngFilesInfo.head()->file->fileName, this);
        if(!temporaryFile->open(QIODevice::WriteOnly)){
            qWarning() << "ошибка при открытии временного файла";
            return;
        }
        onSecondReadyRead();
    }

}

void NetworkManager::onSecondReadyRead() {
    if (readingFileState == ReadingFile && temporaryFile->isOpen()) {
        QByteArray data = socketForData->read(qMin(socketForData->bytesAvailable(), awaitngFilesInfo.head()->file->size - bytesRead));
        temporaryFile->write(data);
        bytesRead += data.size();
        if (bytesRead >= awaitngFilesInfo.head()->file->size) {
            temporaryFile->flush();
            qDebug() << "Файл полностью принят:" << awaitngFilesInfo.head()->file->fileName;
            temporaryFile->close();
            delete temporaryFile;
            temporaryFile = nullptr;
            readingFileState = ReadyForReading;
            bytesRead = 0;
            emit fileLoaded(awaitngFilesInfo.head()->file->fileName, awaitngFilesInfo.head()->file->size);
            awaitngFilesInfo.dequeue();
            checkAwaitingFiles();

            if (m_fileManager) {
                m_fileManager->updateDownloadProgress();
            }
        }
    }
}

void NetworkManager::checkAwaitingFiles(){
    if (awaitngFilesInfo.isEmpty()) {
        readingFileState = NotFile;
        qDebug() << "больше нет доступных файлов для чтения.";
    } else if(readingFileState != ReadingStoped) {
        qDebug() << "Начинаю чтение нового файла.";
        processingFile();
    }
}

QString NetworkManager::getDownloadFolder(){
    QString downloadPath = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation) + "/" + "BlueBird";
    qDebug() << "путь скачивания файлов:" << downloadPath;
    QDir().mkpath(downloadPath);
    return downloadPath;
}

void NetworkManager::stopReadingFile(){
    readingFileState = ReadingStoped;
    qDebug() << "чтение файлов оствновлен.";
}

void NetworkManager::continueReadingFile(){
    readingFileState = ReadyForReading;
    checkAwaitingFiles();
    qDebug() << "чтение фалйлов возобновлено.";
}

void NetworkManager::download(const QString &fileName, const QString &path) {
    if (QFile::exists(getDownloadFolder() + fileName)) {
        downloadWatcher = new QFutureWatcher<bool>(this);
        connect(downloadWatcher, &QFutureWatcher<bool>::finished, this, [fileName, this]() {
            if (downloadWatcher->result()) {
                emit fileDownloaded();
                QFile::remove(getDownloadFolder() + fileName);
                qDebug() << "файл скачен.";
            }
            else {
                emit errorOccured("ошибка копирования файла");
                qWarning() << "ошибка скачивания.";
            }
        });
        QFuture<bool> future = QtConcurrent::run([=]() -> bool {
            return QFile::copy(getDownloadFolder() + fileName, path + fileName);
        });
        downloadWatcher->setFuture(future);
    } else {
        qWarning() << "файл под именем " << fileName << " не найден.";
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


void NetworkManager::sendMessFile(int userID, const QString &text, const QString &path){
    qDebug() << "[NM->sendMessFile] userID ="<<userID<<"text ="<<text<<"path ="<<path;
    QFileInfo fileInfo = QFileInfo(path);

    sendingFileInfo = new SendingMessFile(userID, text, fileInfo.fileName(), fileInfo.size());

    FileManager::instance()->startTrackFile(0, path, fileInfo.size(), 0);

    sendFile(path);
}

void NetworkManager::sendFile(const QString &path) {
    m_currentSendingPath = path;
    sendingFile = new QFile(path, this);
    qDebug() << "[NM] 005";
    if (!sendingFile->open(QIODevice::ReadOnly)) {
        qWarning() << "невозможно открыть отправляемый файл.";
        emit errorOccured("невозможно открыть выбранный файл.");
    } else {
        qDebug() << "[NM] 006";
        connect(socketForData, &QTcpSocket::bytesWritten, this, &NetworkManager::onSecondBytesWritten);
        sendChunk();
    }
}

void NetworkManager::sendChunk() {
    qDebug() << "[NM] 007";
    qDebug() << "[NM] sendingFile = " << this->sendingFile;
    qDebug() << "[NM] sendingFileInfo = " << this->sendingFileInfo;
    QByteArray data = sendingFile->read(qMin(64 * 1024, sendingFileInfo->fileSize - bytesSent));

    socketForData->write(data);

    bytesSent += data.size();

    double currentProgress = static_cast<double>(bytesSent) / sendingFileInfo->fileSize;
    qDebug() << "[NM] Отправлено:" << currentProgress;
    if (!m_currentSendingPath.isEmpty()) {
        DatabaseManager::instance()->updateFileProgress(m_currentSendingPath, currentProgress, "Раздается");
        if (m_fileManager) {
            QVariantMap updateData;
            updateData["progress"] = currentProgress;
            m_fileManager->updateFileInList(sendingFileInfo->fileName, updateData);
        }
    }
    emit currentProgress;
}

void NetworkManager::sendFileInfo() {
    QString message = "mess_file\t" + QString::number(sendingFileInfo->userId) + "\t" + sendingFileInfo->text + "\t" +
        sendingFileInfo->fileName + "\t" + QString::number(sendingFileInfo->fileSize);
    delete sendingFileInfo;
    sendingFileInfo = nullptr;
    return sendText(message);
}

void NetworkManager::onFirstDisconnected(){
    firstConnected = false;
    qDebug() << "первый сокет отключился";
    checkDisconnected();
}

void NetworkManager::onSecondDisconnected(){
    qDebug() << "второй сокет отключился";
    secondConnected = false;
    checkDisconnected();
}

void NetworkManager::onSecondBytesWritten(){
    if (sendingFile->atEnd()) {
        sendingFile->close();
        disconnect(socketForData, &QTcpSocket::bytesWritten, this, &NetworkManager::onSecondBytesWritten);
        emit sendingFinished();
        qDebug() << "файл полностью отправлен";
        sendFileInfo();
    }
    else if (socketForData->bytesToWrite() < 64 * 1024) {
        sendChunk();
    }
}

void NetworkManager::checkDisconnected(){
    if (state != Disconnecting) {
        emit disconnected(true);
        responseWaitingTimer->stop();
        qWarning() << "произошла ошибка и сервер отключился сам.";
    } else {
        if (!(firstConnected || secondConnected)){
            setState(Disconnected);
            waitingDisconnectTimer->stop();
            responseWaitingTimer->stop();
            emit disconnected(false);
            qDebug() << "оба сокета отключены";
        } else {
            qDebug() << "один сокет отключился, ждем второй";
        }
    }
}

void NetworkManager::onFirstConnected(){
    firstConnected = true;
    checkConnected();
}

void NetworkManager::onSecondConnected(){
    secondConnected = true;
    checkConnected();
}

void NetworkManager::checkConnected(){
    if (state != Connecting) {
        qDebug() << "этого не должно было произойти, мы поключились к срверу без заспроса на подключание.";
    } else {
        if(firstConnected && secondConnected) {
            setState(Connected);
            waitingConnectTimer->stop();
            emit connected();
            qDebug() << "оба сокета подключены.";
        } else {
            qDebug() << "один сокет подключен, ждем второй.";
        }
    }
}

void NetworkManager::onWaitingResponseTimeout(){
    qDebug() << "мы не дождались ответа от сервера";
    emit waitingResponseTimeout();
}

void NetworkManager::onWaitingConnectTimeout(){
    if (state != Connecting) {
        qWarning() << "произошла ошибка с таймером исправь код!";
    } else {
        if (!firstConnected) qDebug() << "первый сокет не подключился.";
        if (!secondConnected) qDebug() <<  "второй сокет не подключился.";
        setState(Error);
        emit errorOccured("Connection timeout");
    }
}

void NetworkManager::onWaitingDisconnectTimeout(){
    if (state != Disconnecting) {
        qWarning() << "произошла ошибка с таймером исправь код!";
    } else {
        if (!firstConnected) qDebug() << "первый сокет не подключился.";
        if (!secondConnected) qDebug() <<  "второй сокет не подключился.";
        setState(Error);
        emit errorOccured("Connection timeout");
    }
}

void NetworkManager::onFirstError(){
    qWarning() << "ошибка у первого сокета:" << socketForCommandsAndReceives->errorString();
    setState(Error);
    emit errorOccured("Error on first socket");
}

void NetworkManager::onSecondError(){
    qWarning() << "ошибка на втором сокете:" << socketForData->errorString();
    setState(Error);
    emit errorOccured("Error on second socket");
}

void NetworkManager::abortConnection(){
    waitingConnectTimer->stop();
    waitingDisconnectTimer->stop();
    responseWaitingTimer->stop();
    socketForCommandsAndReceives->abort();
    socketForData->abort();
    firstConnected = false;
    secondConnected = false;
    setState(Disconnected);
    disconnected(true);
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
