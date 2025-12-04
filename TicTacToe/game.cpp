#include "game.h"
#include "../common.h"

Game::Game(QObject *parent) : QObject(parent)
    , Board()
{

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
            emit gameOver("Draw");
        }
    }
    else {
        // invalid move
    }
}
