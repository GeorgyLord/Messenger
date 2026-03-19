#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QTextStream>
#include <QDebug>
#include <QTimer>
#include "networkmanager.h"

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
