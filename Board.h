#pragma once

#include "common.h"
#include <string>

class Board {

public:
    static constexpr int BOARD_WIDTH = 3;
    static constexpr int BOARD_HEIGHT = 3;

    Board();
    CellState GetCell(int x, int y);
    MoveResult Moves(string moveString);
    MoveResult Move(string);
    MoveResult Move(Player player, int x, int y);

    string DrawBoard();
    CellState Grid[3][3];
};
