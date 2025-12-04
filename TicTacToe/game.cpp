#include "game.h"
#include "../common.h"
#include <iostream>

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

    if(result == MoveResult::WINNER_O || result == MoveResult::WINNER_X)
    {
        //emit gameOver();
    }
    else if(result == MoveResult::NONE) {
        const char playerChar = static_cast<char>(player);
        string cellText;
        cellText += playerChar;
        emit setCell(cellText.c_str(), cellIndex);
        printf("Clicked: %c(%i,%i)\n", playerChar, x,  y); fflush(stdout);
    }
    else {
        // invalid move
    }
}
