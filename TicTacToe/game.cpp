#include "game.h"
//#include "../common.h"

Game::Game(QObject *parent) : QObject(parent)
{

}

void Game::handleCellClick(const int cellIndex)
{
    // Player player = Board.MoveCount % 2 == 0 ? Player::X : Player::O;
    // int x = cellIndex / 3;
    // int y = cellIndex % 3;
    // MoveResult result = Board.Move(player, x,  y);

    // if(result == MoveResult::WINNER_O || result == MoveResult::WINNER_X)
    // {
    //     //emit gameOver();
    // }
    // else if(result == MoveResult::NONE) {
    emit setCell(cellIndex);
    // }
    // else {
    //     // invalid move
    // }
}
