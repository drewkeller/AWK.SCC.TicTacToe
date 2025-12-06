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

    // A two-way bindable property requires the following:
    // Class that inherits from QObject
    // Class has Q_OBJECT and QML_ELEMENT macros
    // Q_PROPERTY macro to define the following:
    //   - type and <name> of the binding (QML visible name)
    //   - READ: getter function - define as public function and implement in class
    //   - WRITE: setter function - define as public function and implement in class
    //   - NOTIFY: signal for changes - define in class signals
    // In QML:
    //   - Instatiate the object
    //   - Initialize the bound value, e.g. <name>: "initialValue"
    Q_PROPERTY(QString currentPlayer READ getCurrentPlayer WRITE setCurrentPlayer NOTIFY currentPlayerChanged)

signals:
    void currentPlayerChanged();

    void gameOver(const QString& winner);
    void setCell(const QString& player, const int cellIndex);

public:
    explicit Game(QObject *parent = nullptr);

    QString getCurrentPlayer() const;
    void setCurrentPlayer(QString value);

    Q_INVOKABLE void handleCellClick(const int cellIndex);
    Q_INVOKABLE void handleResetGameClick();

private:
    Board Board;
    void InitializeGame();
    QString m_currentPlayer;
};

#endif // GAME_H
