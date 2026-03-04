#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <iostream>
#include "coreconnector.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("App", "Main");

    //std::cout<<"11111"<<std::endl;
    CoreConnector connector;
    return app.exec();
}
