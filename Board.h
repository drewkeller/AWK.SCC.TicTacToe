#pragma once

#include "common.h"
#include <string>

class Board {

public:
    static constexpr int BOARD_WIDTH = 3;
    static constexpr int BOARD_HEIGHT = 3;
    static constexpr int WINNING_COUNT = 3;
    static constexpr int MAX_MOVES_FOR_DRAW = BOARD_WIDTH * BOARD_HEIGHT - 1;

    Board();
    void InitializeGame();
    CellState GetCell(int row, int col);
    MoveResult Moves(string moveString);
    MoveResult Move(string);
    MoveResult Move(Player player, int row, int col);
    bool HasSamePlayer(vector<Coordinate> coordinates);
    MoveResult EvaluateGame();
    string DrawBoard();

    CellState Grid[3][3];
    Player LastPlayer;
    int MoveCount;
};
