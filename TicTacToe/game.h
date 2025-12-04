#ifndef GAME_H
#define GAME_H

#include <QObject>
#include <QQmlEngine>
#include <qqml.h>
#include "../Board.h"

class Game : public QObject
{
    Q_OBJECT
    QML_ELEMENT

signals:
    //void gameOver(const QString& winner);
    void setCell(const QString& player, const int cellIndex);

public:
    explicit Game(QObject *parent = nullptr);

    Q_INVOKABLE void handleCellClick(const int cellIndex);

private:
    Board Board;
};

#endif // GAME_H
