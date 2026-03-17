#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QTextStream>
#include <QDebug>
#include <QFile>
#include <QFileInfo>
#include <QTimer>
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

    QString message = "help";
    QTextStream out(stdout);

    //QFileInfo info("comand.txt");
    //if (info.size() == 0) {
    //  out << "err1";
    //}

    //QFile file("comand.txt");
    //if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
    //QTextStream in(&file);
    //message = in.readLine();
    //}

    //file.close();



    if (message.isEmpty()) {
        out << "комнда пустая.";
    } else {

        Client client;

        QString host = "127.0.0.1";
        qint32 port = 8000;

        client.connectToServer(host, port);
        client.sendText(message);
        while (true) {
            if (client.getState() == false) {
                return 0;
            }
        }
    }

    return app.exec();
}
