#pragma once

#include "Print.h"
#include <string>
#include <iostream>
#include <vector>

using namespace std;

typedef struct Coordinate {
    int X;
    int Y;
} Coordinate;

typedef enum Player {
    NONE = '-',
    X = 'X',
    O = 'O',
} Player;

typedef enum class CellState {
    EMPTY = '-',
    X = Player::X,
    O = Player::O,
} CellState;

typedef enum class MoveResult {
    NONE = '-',
    WINNER_X = Player::X,
    WINNER_O = Player::O,
    DRAW = 'Z',
    OCCUPIED_SQUARE = 1,
    INVALID_MOVE_STRING,
    INVALID_MOVES_STRING,
    TURN_OUT_OF_ORDER,
} MoveResult;
