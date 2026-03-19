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

    if (!DatabaseManager::initialize()) {
        qWarning() << "Failed to initialize database!";
    }

    QQmlApplicationEngine engine;


    // создание моделей
    CoreConnector coreConnector;
    MessageModel messageModel;

    // регистрация объектов в qml, чтобы стали доступен в любом qml
    engine.rootContext()->setContextProperty("coreConnector", &coreConnector);
    engine.rootContext()->setContextProperty("messageModel", &messageModel);

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("App", "Login");
    engine.loadFromModule("App", "Dialog");
    engine.loadFromModule("App", "Filesharer");
    engine.loadFromModule("App", "Settings");
    engine.loadFromModule("App", "Main");

    // Создаем клиент в куче, чтобы он не уничтожился после выхода из блока
    NetworkManager *client = new NetworkManager(&app);

    QTimer::singleShot(1000, [client]() {
        QString message = "help";

        if (message.isEmpty()) {
            qDebug() << "команда пустая.";
        } else {
            QString host = "192.168.1.10";
            qint32 port = 8000;

            client->connectToServer(host, port);
            client->sendText(message);
        }
    });

    return app.exec();
}
