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
