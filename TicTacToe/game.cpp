#include "game.h"
#include "../common.h"

namespace {
    const QString GAME_NOT_OVER = "";
    const QString GAME_OVER_DRAW = "Draw";
    const QString PLAYER_X = "X";
    const QString PLAYER_Y = "Y";
    const QString EMPTY_CELL = "";
}

Game::Game(QObject *parent) : QObject(parent)
    , Board()
{
    InitializeGame();
}

QString Game::getCurrentPlayer() const { return m_currentPlayer; }
void Game::setCurrentPlayer(QString value) { m_currentPlayer = value; emit currentPlayerChanged(); }

void Game::InitializeGame()
{
    Board.InitializeGame();

    emit gameOver(GAME_NOT_OVER);

    for(int cellIndex = 0; cellIndex < 9; cellIndex++) {
        emit setCell(EMPTY_CELL, cellIndex);
    }

    setCurrentPlayer("X");
}

void Game::handleResetGameClick()
{
    InitializeGame();
}

void Game::handleCellClick(const int cellIndex)
{
    Player player = Board.MoveCount % 2 == 0 ? Player::X : Player::O;
    int x = cellIndex / 3;
    int y = cellIndex % 3;
    MoveResult result = Board.Move(player, x,  y);

    bool hasWinner = result == MoveResult::WINNER_O || result == MoveResult::WINNER_X;
    bool isDraw = result == MoveResult::DRAW;
    bool validMove = hasWinner || isDraw || result == MoveResult::NONE;

    if(validMove) {
        const char playerChar = static_cast<char>(player);
        string cellText;
        cellText += playerChar;
        emit setCell(cellText.c_str(), cellIndex);
        printf("Clicked: %c(%i,%i)\n", playerChar, x,  y); fflush(stdout);

        if(hasWinner) {
            emit gameOver(cellText.c_str());
        } else if(isDraw) {
            emit gameOver(GAME_OVER_DRAW);
        } else {
            QString nextPlayer = Board.MoveCount % 2 == 0 ? "X" : "O";
            setCurrentPlayer(nextPlayer);
        }
    }
    else {
        // invalid move
    }
}
