#ifndef MYSINGLETON_H
#define MYSINGLETON_H

#include <QObject>
#include <QQmlEngine>

class Logger2 : public QObject, public std::streambuf
{
    Q_OBJECT

public:
    static Logger2* getInstance(QObject *parent =nullptr){
        if(!loggerInstance) {
            loggerInstance = new Logger2(parent);
        }
        return loggerInstance;
    }

    static QObject* qmlTypeProvider(QQmlEngine* engine, QJSEngine*)
    {
        engine->setObjectOwnership(getInstance(), QQmlEngine::CppOwnership);
        return loggerInstance;
    }

    //Q_INVOKABLE void test();
    void writeLog(const QString&);

signals:
    void errorMessage(const QString&);
    void messageLogged(const QString&);

protected:
    virtual int overflow(int c) override;
    // virtual int sync() override;
    // virtual std::streamsize xsputn(const char* s, std::streamsize count) override;
    // virtual int sputc(char c);

private:
    explicit Logger2(QObject *parent = nullptr);
    ~Logger2();

    static Logger2* loggerInstance;

    std::streambuf* originalCoutBuf;
    std::string buffer;
};

void customMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg);

#endif // MYSINGLETON_H

