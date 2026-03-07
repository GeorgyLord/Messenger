#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QTextStream>
#include "client.h"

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

    QTextStream in(stdin);
    Client client;

    QString host = "127.0.0.1";
    qint32 port = 8000;

    client.connectToServer(host, port);
    QString message;
    while (true){
        message = in.readLine();
        if (message.toStdString() == "exit") {
            break;
        }
        client.sendText(message);
    }

    return app.exec();
}
