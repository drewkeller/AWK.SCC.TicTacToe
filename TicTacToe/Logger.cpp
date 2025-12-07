#include "Logger.h"
#include <QTimer>
#include <QTime>
#include <iostream>

Logger2* Logger2::loggerInstance = nullptr;

Logger2::Logger2(QObject *parent) : QObject(parent)
{
    originalCoutBuf = std::cout.rdbuf();
    std::cout.rdbuf(this);
    // this causes every write to be sent to overflow
    setp(nullptr, nullptr);
}

Logger2::~Logger2()
{
    // Restore original cout streambuf
    std::cout.rdbuf(originalCoutBuf);
}

void Logger2::writeLog(const QString& msg) {
    emit messageLogged(msg);
    printf("Emitting %s\n", qPrintable(msg));
}

void customMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString& message)
{
    Logger2::getInstance()->writeLog(message);
}

int Logger2::overflow(int c)
{
    if (c != EOF && c != '\0') {
        if (c == '\n') {
            QString text = QString::fromStdString(buffer);
            Logger2::getInstance()->writeLog(text);
            buffer.clear();
        } else {
            buffer += static_cast<char>(c);
        }
    }
    return c;
}
