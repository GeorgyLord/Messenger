// Copyright 2026 BlueBird Team

#include <QApplication>
#include "ui/mainwindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    return app.exec();
}


// #include <QDebug>
// #include <QGuiApplication>
// #include <QQmlApplicationEngine>
// #include <QQmlContext>
// #include <QQuickItem>
// #include <QtQuickControls2/QQuickStyle>
// #include <QSettings>
// #include <QTextStream>
// #include <QTimer>

// #include "coreconnector.h" // NOLINT
// #include "databasemanager.h" // NOLINT
// #include "filemanager.h" // NOLINT
// #include "messagemodel.h" // NOLINT
// #include "networkmanager.h" // NOLINT
// #include "sessionmanager.h" // NOLINT
// #include "hashcrc.h" // NOLINT
// // #include "core/AppController.h"

// int main(int argc, char *argv[]) {
//     QGuiApplication app(argc, argv);
//     QSettings settings;

//     QQuickStyle::setStyle("Universal");

//     qRegisterMetaType<Message>();
//     qRegisterMetaType<QSharedPointer<Message>>();

//     QQmlApplicationEngine engine;

//     // создание моделей
//     CoreConnector coreConnector;
//     FileManager *fileManager = FileManager::instance(&app);
//     NetworkManager *client = new NetworkManager(&app);
//     DatabaseManager *databaseManager = new DatabaseManager(&app);
//     MessageModel *messageModel = new MessageModel(databaseManager, &app);
//     HashCRC hashCrc;

//     if (!databaseManager->initialize()) {
//         qWarning() << "Failed to initialize database!";
//     }

//     coreConnector.setNetworkManager(client);
//     coreConnector.setMessageModel(messageModel);

//     // регистрация объектов в qml, чтобы стали доступен в любом qml
//     engine.rootContext()->setContextProperty("Session",
//                                              SessionManager::instance());
//     engine.rootContext()->setContextProperty("coreConnector", &coreConnector);
//     engine.rootContext()->setContextProperty("messageModel", messageModel);
//     engine.rootContext()->setContextProperty("networkManager", client);
//     engine.rootContext()->setContextProperty("databaseManager",
//                                              databaseManager);
//     engine.rootContext()->setContextProperty("fileManager", fileManager);
//     engine.rootContext()->setContextProperty("hashCRC", &hashCrc);
//     databaseManager->set_networkManager(client);
//     messageModel->set_networkManager(client);
//     fileManager->setNetworkManager(client);
//     fileManager->loadFilesFromDatabase();


//     QObject::connect(
//         &engine,
//         &QQmlApplicationEngine::objectCreationFailed,
//         &app,
//         []() {
//             qDebug() << "Closing application";
//             QCoreApplication::exit(-1);
//         },
//         Qt::QueuedConnection);

//     engine.loadFromModule("App", "Main");


//     QString host = "188.127.254.3";
//     qint32 port = 8002;

//     client->connectToServer(host, port);

//     QTimer *statusTimer = new QTimer(&app);
//     statusTimer->setInterval(5000);

//     QObject::connect(statusTimer, &QTimer::timeout,
//                      [client, databaseManager, fileManager]() {
//         if (!SessionManager::instance()->username().isEmpty()) {
//             QStringList partners = databaseManager->getChatPartnersList();
//             for (const QString &partner : partners) {
//                 int partnerId = databaseManager->getUserIdByUsername(partner);
//                 if (partnerId != -1) {
//                     qDebug() << "[Main->StatusTimer] Запрос статуса для:"
//                              << partner << "ID:" << partnerId;
//                     client->sendStatusUser(partnerId);
//                 }
//             }
//         }
//         fileManager->updateDownloadProgress();
//         // FileManager::instance()->loadFilesFromDatabase();
//     });
//     QObject::connect(client, &NetworkManager::loginSuccess, [statusTimer]() {
//         qDebug() << "[Main->StatusTimer] запускаем таймер статусов";
//         statusTimer->start();
//     });
//     QObject::connect(client, &NetworkManager::disconnected, [statusTimer]() {
//         qDebug() << "[Main->StatusTimer] останавливаем таймер статусов";
//         statusTimer->stop();
//     });

//     return app.exec();
// }
