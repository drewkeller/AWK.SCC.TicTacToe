#include "Board.h"
#include <regex>

namespace {
}

Board::Board()
: Grid()
{
    for(int x = 0; x < BOARD_WIDTH; x++) {
        for(int y = 0; y < BOARD_HEIGHT; y++) {
            Grid[x][y] = CellState::EMPTY;
        }
    }
}

string Board::DrawBoard() 
{
    string output = "";
    for(int x = 0; x < BOARD_WIDTH; x++) {
        for(int y = 0; y < BOARD_HEIGHT; y++) {
            output += static_cast<char>(Grid[x][y]);
        }
        output += '\n';
    }
    return output;
}

CellState Board::GetCell(int x, int y) {
    return Grid[x][y];
}

MoveResult Board::Move(string moveString)
{
    // This should really use some error checking, 
    // perhaps a MoveParser class to handle it.
    char player = moveString[0];
    int x = moveString[2] - '0';
    int y = moveString[4] - '0';
    return Move(static_cast<Player>(player), x, y);
}

MoveResult Board::Move(Player player, int x, int y)
{
    MoveResult moveResult = MoveResult::NONE;
    if(Grid[x][y] == CellState::EMPTY) {
        Grid[x][y] = static_cast<CellState>(player);
    } else {
        moveResult = MoveResult::OCCUPIED_SQUARE;
    }
    return moveResult;
}
