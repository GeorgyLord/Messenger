#include <QGuiApplication>
#include <QQmlApplicationEngine>
//#include <iostream>
#include "coreconnector.h"
#include <QQmlContext>
#include "databasemanager.h"
#include "messagemodel.h"
#include <QTextStream>
#include <QDebug>
#include <QTimer>
#include "networkmanager.h"
#include <QQuickItem>
#include <QtQuickControls2/QQuickStyle>
#include <QSettings>
#include "sessionmanager.h"
#include "filemanager.h"


int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QSettings settings;
    /*
        СТИЛИ
          Basic
          Fusion
          Material
          Universal
     */
    settings.setValue("QtQuickControls/Style", "Universal");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Universal");

    qRegisterMetaType<Message>();
    qRegisterMetaType<QSharedPointer<Message>>();

    QQmlApplicationEngine engine;


    // создание моделей
    CoreConnector coreConnector;
    FileManager *fileManager = FileManager::instance(&app);
    NetworkManager *client = new NetworkManager(&app);
    DatabaseManager *databaseManager = new DatabaseManager(&app);

    if (!databaseManager->initialize()) {
        qWarning() << "Failed to initialize database!";
    }
    MessageModel *messageModel = new MessageModel(databaseManager, &app);

    coreConnector.setNetworkManager(client);
    coreConnector.setMessageModel(messageModel);

    // регистрация объектов в qml, чтобы стали доступен в любом qml
    engine.rootContext()->setContextProperty("Session", SessionManager::instance());
    engine.rootContext()->setContextProperty("coreConnector", &coreConnector);
    engine.rootContext()->setContextProperty("messageModel", messageModel);
    engine.rootContext()->setContextProperty("networkManager", client);
    engine.rootContext()->setContextProperty("databaseManager", databaseManager);
    engine.rootContext()->setContextProperty("fileManager", fileManager);
    databaseManager->set_networkManager(client);
    messageModel->set_networkManager(client);
    fileManager->setNetworkManager(client);
    fileManager->loadFilesFromDatabase();
    // client->setFileManager(fileManager);


    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() {
            //delete client;
            qDebug() << "Closing application...";
            QCoreApplication::exit(-1);
        },
        Qt::QueuedConnection);

    engine.loadFromModule("App", "Main");


    QString host = "188.127.254.3";
    qint32 port = 8082;

    client->connectToServer(host, port);

    QTimer *statusTimer = new QTimer(&app);
    statusTimer->setInterval(5000);

    QObject::connect(statusTimer, &QTimer::timeout, [client, databaseManager, fileManager]() {
        if (!SessionManager::instance()->username().isEmpty()) {
            QStringList partners = databaseManager->getChatPartnersList();
            for (const QString &partner : partners) {
                int partnerId = databaseManager->getUserIdByUsername(partner);
                if (partnerId != -1) {
                    qDebug() << "[Main->StatusTimer] Запрос статуса для:" << partner << "ID:" << partnerId;
                    client->sendStatusUser(partnerId);
                }
            }
        }
        fileManager->updateDownloadProgress();
    });
    QObject::connect(client, &NetworkManager::loginSuccess, [statusTimer]() {
        qDebug() << "[Main->StatusTimer] Логин успешен, запускаем таймер статусов";
        statusTimer->start();
        //messageModel->loadMessagesForContact(
    });
    QObject::connect(client, &NetworkManager::disconnected, [statusTimer]() {
        qDebug() << "[Main->StatusTimer] Отключение, останавливаем таймер статусов";
        statusTimer->stop();
    });
    //FileManager::instance()->startTrackFile(0, "TEST", 1);
    //fileManager::startTrackFile(0, "TEST", 456454);
    //ileManager->startTrackFile(0, "C:/Users/Georgy/Downloads/951.xml", 2, 0);


    // QTimer timer;
    // QObject::connect(&timer, &QTimer::timeout, []() {
    //     qDebug() << "Прошло 5 секунд!";
    // });
    // timer.start(5000);



    //QObject *rootObject = engine.rootObjects().first();

    //QMetaObject::invokeMethod(rootObject, "showDialogPage");

    //client->simulateRawResponse("230: userID=11 logged in");

    // СИМУЛЯЦИЯ ВХОДА В АККАУНТ
    //client->simulateLogin(12, "My");

    // СОЗДАНИЕ ЧАТА
    //databaseManager->createChat("My friend");

    //databaseManager->saveMessage(1, 1, "textt", "from", "to", 0, 146654658);

    // СИМУЛЯЦИЯ ПОЛУЧЕНИЯ СООБЩЕНИЯ
    //client->simulateIncomingMessage(1, "user1", 1, QString::fromUtf8("New test\n\0", 10));

    //qDebug() << client->getCurrentUserId();

    //emit client->loginResponse(1, "logged in");

    //client->emitResponseSignals();
    // QTimer::singleShot(5000, client, [client]() {
    //     qDebug() << "11111!!!!!!!";
    //     client->testFindUserResponse(); // Вызываем тестовый метод
    //     qDebug() << "22222!!!!!!!";
    // });

    //databaseManager->createChat(1, 2);

    //messageModel->addReceivedMessage("12", "My friend 2");

    // СИМУЛЯЦИЯ НАХОЖДЕНИЯ ПОЛЬЗОВАТЕЛЕЙ
    //emit client->testFindUserResponse();
    // QTimer::singleShot(1000, client, [client]() {
    //     emit client->testFindUserResponse();
    // });

    //messageModel->clear();
    //databaseManager->updatePartners();
    // qDebug() << databaseManager->getChatPartnersList();
    // ТЕСТ
    /*
    QTimer::singleShot(5000, client, [client]() {
        // qDebug() << "[Main] Имитация ответа сервера через 5 секунд";
        emit client->loginResponse(1, "logged in");
        // messageModel->addMessage("New", "NoneName", "Me", true);
    });

    QTimer::singleShot(10000, messageModel, [messageModel]() {
        // qDebug() << "[Main] Имитация ответа сервера через 5 секунд";
        // emit client->loginResponse(1, "logged in");
        messageModel->addMessage("New", "NoneName", "Me", true);
    });
    */

    return app.exec();
}
