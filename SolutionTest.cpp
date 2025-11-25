#include "common.h"
#include "Solution.h"
#include "Board.h"
#include <gtest/gtest.h>
#include <gmock/gmock.h>

using namespace testing;
using namespace std;

class SolutionTest : public Test {
public:
    Solution solution;
};

class BoardTest : public Test {
public:
    BoardTest() :
    Board()
    {

    }
    Board Board;
};

TEST_F(BoardTest, GIVEN_NoMoves_WHEN_DrawBoard_THEN_ExpectedOutput)
{
    EXPECT_THAT("---\n---\n---\n", Board.DrawBoard());
}

TEST_F(BoardTest, GIVEN_NoMoves_WHEN_GetCell_THEN_ReturnsEmpty)
{
    for(int x = 0; x < Board::BOARD_WIDTH; x++) {
        for(int y = 0; y < Board::BOARD_HEIGHT; y++) {
            EXPECT_THAT(CellState::EMPTY, Board.GetCell(x, y));
        }
    }
}

TEST_F(BoardTest, GIVEN_Move_WHEN_GetCell_THEN_ReturnsCorrectCellState)
{
    EXPECT_THAT(MoveResult::NONE, Board.Move(Player::X, 0,1));
    EXPECT_THAT(CellState::X, Board.GetCell(0,1));
}

TEST_F(BoardTest, GIVEN_MoveString_WHEN_GetCell_THEN_ReturnsCorrectCellState)
{
    EXPECT_THAT(MoveResult::NONE, Board.Move("X(0,1)"));
    EXPECT_THAT(CellState::X, Board.GetCell(0,1));
}

TEST_F(BoardTest, GIVEN_MoveIntoOccupiedCell_WHEN_GetCell_THEN_ReturnsInvalidMove)
{
    EXPECT_THAT(MoveResult::NONE, Board.Move("X(0,1)"));
    EXPECT_THAT(MoveResult::OCCUPIED_SQUARE, Board.Move("O(0,1)"));
    
}
