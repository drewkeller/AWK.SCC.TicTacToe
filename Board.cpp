#include "Board.h"
#include <regex>

namespace {
}

Board::Board()
: Grid()
, LastPlayer(Player::NONE)
, MoveCount(0)
{
    InitializeGame();
}

void Board::InitializeGame()
{
    for(int row = 0; row < BOARD_WIDTH; row++) {
        for(int col = 0; col < BOARD_HEIGHT; col++) {
            Grid[row][col] = CellState::EMPTY;
        }
    }

    LastPlayer = Player::NONE;
    MoveCount = 0;
}

string Board::DrawBoard() 
{
    string output = "";
    for(int row = 0; row < BOARD_HEIGHT; row++) {
        for(int col = 0; col < BOARD_WIDTH; col++) {
            output += static_cast<char>(Grid[row][col]);
        }
        output += '\n';
    }
    return output;
}

CellState Board::GetCell(int row, int col) {
    return Grid[row][col];
}

MoveResult Board::Moves(string moveString)
{
    MoveResult moveResult = MoveResult::INVALID_MOVES_STRING;

    string oneMove = "[OX]\\([012],[012]\\)";
    string movePattern = "("+oneMove+")";
    regex moveRegex(movePattern);
    //cout << "movePattern: \"" << movePattern << "\"" << endl;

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
        if(player != LastPlayer) {
            LastPlayer = static_cast<Player>(player);
            int row = moveString[2] - '0';
            int col = moveString[4] - '0';
            moveResult = Move(static_cast<Player>(player), row, col);
        } else {
            moveResult = MoveResult::TURN_OUT_OF_ORDER;
        }
    }
    return moveResult;
}

MoveResult Board::Move(Player player, int row, int col)
{
    MoveResult moveResult = MoveResult::NONE;
    if(Grid[row][col] == CellState::EMPTY) {
        MoveCount++;
        Grid[row][col] = static_cast<CellState>(player);
        printf("%c(%i,%i)\n", player, row, col);
        moveResult = EvaluateGame();
    } else {
        moveResult = MoveResult::OCCUPIED_SQUARE;
    }
    return moveResult;
}

bool Board::HasSamePlayer(vector<Coordinate> coordinates)
{
    // get value of first cell
    CellState firstCell = GetCell(coordinates[0].X, coordinates[0].Y);
    // check if the rest of the cells match the first one
    bool result = firstCell != CellState::EMPTY;
    for(int i = 1; i < coordinates.size() && result == true; i++)
    {
        result = GetCell(coordinates[i].X, coordinates[i].Y) == firstCell;
    }
    return result;
}

MoveResult Board::EvaluateGame()
{
    int count = 0;
    MoveResult winner = MoveResult::NONE;

    // check for a winning row
    for(int row = 0; row < BOARD_HEIGHT && winner == MoveResult::NONE; ++row) {
        if( HasSamePlayer({ {row,0}, {row,1}, {row,2} }) ) {
            winner = static_cast<MoveResult>(GetCell(row, 0));
            printf("%c wins on row %i\n", static_cast<char>(winner), row);
            cout << DrawBoard() << endl;
        }
    }

    // check for a winning column
    for(int col = 0; col < BOARD_WIDTH && winner == MoveResult::NONE; ++col) {
        if( HasSamePlayer({ {0,col}, {1,col}, {2,col} }) ) {
            winner = static_cast<MoveResult>(GetCell(0, col));
            printf("%c wins on col %i\n", static_cast<char>(winner), col);
            cout << DrawBoard() << endl;
        }
    }

    // check for winning diagonal
    if( HasSamePlayer({ {0,0}, {1,1}, {2,2} }) ) {
        winner = static_cast<MoveResult>(GetCell(0, 0));
        printf("%c wins on diagonal\n", static_cast<char>(winner));
        cout << DrawBoard() << endl;
    }
    if( HasSamePlayer({ {2,0}, {1,1}, {0,2} }) ) {
        winner = static_cast<MoveResult>(GetCell(0, 2));
        printf("%c wins on diagonal\n", static_cast<char>(winner));
        cout << DrawBoard() << endl;
    }

    // check for draw
    if(winner == MoveResult::NONE && MoveCount >= MAX_MOVES_FOR_DRAW) {
        winner = MoveResult::DRAW;
    }

    return winner;
}
