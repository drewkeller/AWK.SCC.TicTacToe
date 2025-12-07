#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "Logger.h"
#include <cstdio>
#include "../Print.h"

int main(int argc, char *argv[])
{
    // Redirect standard output
    StartRedirect(Logger2::getInstance());

    // Install the custom message handler
    qInstallMessageHandler(customMessageHandler);
    qmlRegisterSingletonType<Logger2>("Logger2", 1, 0, "LoggerItem", Logger2::qmlTypeProvider);

    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    engine.loadFromModule("TicTacToe", "Main");

    int exitCode = app.exec();
    StopRedirect();
    return exitCode;
}
