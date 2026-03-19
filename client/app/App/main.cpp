#include <QGuiApplication>
#include <QQmlApplicationEngine>
//#include <iostream>
#include "coreconnector.h"
#include <QQmlContext>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    CoreConnector coreConnector;
    // чтобы стал доступен в любом qml
    engine.rootContext()->setContextProperty("coreConnector", &coreConnector);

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
    return app.exec();
}
