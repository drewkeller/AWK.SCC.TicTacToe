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

template<typename T>
void Quote(const T& value, ostream *os) {
    constexpr char Q = '\'';
    *os << Q << static_cast<char>(value) << Q;
}

template<typename T>
void PrintNumberOrChar(const T& value, ostream *os) {
    int intValue = static_cast<int>(value);
    if(intValue < 30)
        *os << intValue;
    else
        Quote(value, os);
}

void PrintTo(const Player player, ostream *os)
{
    PrintNumberOrChar(player, os);
}

void PrintTo(const CellState cellState, ostream *os)
{
    PrintNumberOrChar(cellState, os);
}

void PrintTo(const MoveResult moveResult, ostream *os)
{
    PrintNumberOrChar(moveResult, os);
}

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
    for(int row = 0; row < Board::BOARD_HEIGHT; row++) {
        for(int col = 0; col < Board::BOARD_WIDTH; col++) {
            EXPECT_THAT(CellState::EMPTY, Board.GetCell(row, col));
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

TEST_F(BoardTest, GIVEN_OneMovesWithMovesString_WHEN_GetCell_THEN_ReturnsCorrectCellState)
{
    EXPECT_THAT(MoveResult::NONE, Board.Moves("X(0,0)"));
    EXPECT_THAT(CellState::X, Board.GetCell(0,0));
}

TEST_F(BoardTest, GIVEN_SeriesOfMoves_THEN_BoardContainsCorrectMoves)
{
    EXPECT_THAT(MoveResult::NONE, Board.Moves("X(0,0), O(1,0), X(0,1), O(1,1), X(2,2)"));
    EXPECT_THAT(CellState::X, Board.GetCell(0,0));
    EXPECT_THAT(CellState::O, Board.GetCell(1,0));
    EXPECT_THAT(CellState::X, Board.GetCell(0,1));
    EXPECT_THAT(CellState::O, Board.GetCell(1,1));
    EXPECT_THAT(CellState::X, Board.GetCell(2,2));
    EXPECT_THAT("XX-\nOO-\n--X\n", Board.DrawBoard());
}

TEST_F(BoardTest, GIVEN_XWinsTopRow_THEN_XIsWinner)
{
    EXPECT_THAT(MoveResult::WINNER_X, Board.Moves("X(0,0), O(1,0), X(0,1), O(1,1), X(0,2)"));
}

TEST_F(BoardTest, GIVEN_OWinsSecondRow_THEN_OIsWinner)
{
    EXPECT_THAT(MoveResult::WINNER_O, Board.Moves("X(0,0), O(1,0), X(0,1), O(1,1), X(2,2), O(1,2)"));
}

TEST_F(BoardTest, GIVEN_XWinsDiagonal_THEN_XIsWinner)
{
    EXPECT_THAT(MoveResult::WINNER_X, Board.Moves("X(0,0), O(1,0), X(1,1), O(0,1), X(2,2)"));
}

TEST_F(BoardTest, GIVEN_OWinsReverseDiagonal_THEN_OIsWinner)
{
    EXPECT_THAT(MoveResult::WINNER_O, Board.Moves("X(1,0), O(0,0), X(1,2), O(1,1), X(2,0), O(2,2)"));
}

TEST_F(BoardTest, WHEN_XMovesOutOfTurn_THEN_Error)
{
    EXPECT_THAT(MoveResult::TURN_OUT_OF_ORDER, Board.Moves("X(0,0), X(0,1)"));
}

TEST_F(BoardTest, WHEN_YMovesOutOfTurn_THEN_Error)
{
    EXPECT_THAT(MoveResult::TURN_OUT_OF_ORDER, Board.Moves("X(0,0), O(0,1), O(0,0)"));
}

TEST_F(BoardTest, GIVEN_MaxMoves_THEN_GameIsDraw) {
    EXPECT_THAT(MoveResult::DRAW, Board.Moves("(0,0), O(0,1), X(0,2), O(1,0), X(1,1), O(2,0), X(1,2), O(2,2), X(2,1)"));
}
