#pragma once

#include <string>

using namespace std;

typedef enum Player {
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
} MoveResult;
