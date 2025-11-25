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

MoveResult Board::Moves(string moveString)
{
    MoveResult moveResult = MoveResult::INVALID_MOVES_STRING;

    string oneMove = "[OX]\\([012],[012]\\)";
    string movePattern = "("+oneMove+")";
    regex moveRegex(movePattern);
    cout << "movePattern: \"" << movePattern << "\"" << endl;

    // need to use iterator in order to find ALL matches (i.e. global option)
    sregex_iterator it(moveString.begin(), moveString.end(), moveRegex);
    // default-constructed iterator to mark the end
    sregex_iterator end;

    for(; it != end; ++it)
    {
        smatch match = *it;
        cout << "Match: \"" << match.str() << "\"" << endl;
        moveResult = Move(match.str());
        if(moveResult != MoveResult::NONE) {
            break;
        }
    }

    return moveResult;
}

MoveResult Board::Move(string moveString)
{
    // This should really use some error checking, 
    // perhaps a MoveParser class to handle it.
    MoveResult moveResult = MoveResult::INVALID_MOVE_STRING;
    if(moveString.size() > 5) {
        char player = moveString[0];
        int x = moveString[2] - '0';
        int y = moveString[4] - '0';
        moveResult = Move(static_cast<Player>(player), x, y);
    }
    return moveResult;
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
