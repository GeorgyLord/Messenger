#include <QGuiApplication>
#include <QQmlApplicationEngine>
//#include <iostream>
#include "coreconnector.h"
#include <QQmlContext>
#include "databasemanager.h"
#include "messagemodel.h"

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
    return app.exec();
}
