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

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    DatabaseManager databaseManager;

    qRegisterMetaType<Message>();
    qRegisterMetaType<QSharedPointer<Message>>();

    if (!databaseManager.initialize()) {
        qWarning() << "Failed to initialize database!";
    }

    QQmlApplicationEngine engine;


    // создание моделей
    CoreConnector coreConnector;
    MessageModel messageModel;
    NetworkManager networkManager;
    // DatabaseManager databaseManager;

    coreConnector.setNetworkManager(&networkManager);

    // регистрация объектов в qml, чтобы стали доступен в любом qml
    engine.rootContext()->setContextProperty("coreConnector", &coreConnector);
    engine.rootContext()->setContextProperty("messageModel", &messageModel);
    engine.rootContext()->setContextProperty("networkManager", &networkManager);
    engine.rootContext()->setContextProperty("databaseManager", &databaseManager);

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("App", "Main");
    // Создаем клиент в куче, чтобы он не уничтожился после выхода из блока
    /*
    NetworkManager *client = new NetworkManager(&app);

    QString host = "192.168.1.12";
    qint32 port = 8000;

    client->connectToServer(host, port);
    QTimer::singleShot(1000, [client]() {
        client->sendRegister(QString("user2"), QString("1"), QString("Test"));
    });
    */

    return app.exec();
}
