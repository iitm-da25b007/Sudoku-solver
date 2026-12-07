#include <iostream>
#include <string>
#include <chrono>

#include "sudoku.h"
using namespace std;

namespace {
int testsPassed = 0;
int testsFailed = 0;

void runTest(const string& testName, bool condition) {
    if (condition) {
        cout << "[PASS] " << testName << '\n';
        ++testsPassed;
    } else {
        cout << "[FAIL] " << testName << '\n';
        ++testsFailed;
    }
}

bool boardsEqual(const int first[9][9], const int second[9][9]) {
    for (int row = 0; row < 9; ++row) {
        for (int col = 0; col < 9; ++col) {
            if (first[row][col] != second[row][col]) {
                return false;
            }
        }
    }
    return true;
}

bool isSolved(int board[9][9]) {
    if (!isBoardValid(board)) {
        return false;
    }

    for (int row = 0; row < 9; ++row) {
        for (int col = 0; col < 9; ++col) {
            if (board[row][col] == 0) {
                return false;
            }
        }
    }

    return true;
}

void copyBoard(const int source[9][9], int destination[9][9]) {
    for (int row = 0; row < 9; ++row) {
        for (int col = 0; col < 9; ++col) {
            destination[row][col] = source[row][col];
        }
    }
}

// Every non-zero cell of the original must be unchanged in the solved board.
bool preservesClues(const int original[9][9], const int solved[9][9]) {
    for (int row = 0; row < 9; ++row) {
        for (int col = 0; col < 9; ++col) {
            if (original[row][col] != 0 &&
                original[row][col] != solved[row][col]) {
                return false;
            }
        }
    }
    return true;
}

void testAlreadySolvedBoard() {
    int board[9][9] = {
        {5, 3, 4, 6, 7, 8, 9, 1, 2},
        {6, 7, 2, 1, 9, 5, 3, 4, 8},
        {1, 9, 8, 3, 4, 2, 5, 6, 7},
        {8, 5, 9, 7, 6, 1, 4, 2, 3},
        {4, 2, 6, 8, 5, 3, 7, 9, 1},
        {7, 1, 3, 9, 2, 4, 8, 5, 6},
        {9, 6, 1, 5, 3, 7, 2, 8, 4},
        {2, 8, 7, 4, 1, 9, 6, 3, 5},
        {3, 4, 5, 2, 8, 6, 1, 7, 9}
    };
    int original[9][9];
    copyBoard(board, original);

    const bool result = solveSudoku(board);

    runTest(
        "Already solved board is accepted and remains unchanged",
        result && isSolved(board) && boardsEqual(board, original)
    );
}

void testEmptyBoard() {
    int board[9][9] = {};

    runTest("Empty board is valid", isBoardValid(board));

    const bool result = solveSudoku(board);

    runTest(
        "Empty board can be solved",
        result && isSolved(board)
    );
}

void testEasyPuzzle() {
    int board[9][9] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };
    int original[9][9];
    copyBoard(board, original);

    runTest("Easy puzzle is a valid board", isBoardValid(board));

    recursionCalls = 0;
    const auto start = chrono::steady_clock::now();
    const bool result = solveSudoku(board);
    const auto end = chrono::steady_clock::now();
    const auto elapsed = chrono::duration_cast<chrono::milliseconds>(end - start).count();

    cout << "\n[PERFORMANCE] Easy Puzzle\n";
    cout << "Time taken: " << elapsed << " milliseconds\n";
    cout << "Recursion calls: " << recursionCalls << "\n\n";

    runTest(
        "Easy puzzle is solved correctly",
        result && isSolved(board) && preservesClues(original, board)
    );
}

void testDifficultPuzzle() {
    int board[9][9] = {
        {1, 0, 0, 0, 0, 7, 0, 9, 0},
        {0, 3, 0, 0, 2, 0, 0, 0, 8},
        {0, 0, 9, 6, 0, 0, 5, 0, 0},
        {0, 0, 5, 3, 0, 0, 9, 0, 0},
        {0, 1, 0, 0, 8, 0, 0, 0, 2},
        {6, 0, 0, 0, 0, 4, 0, 0, 0},
        {3, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 4, 0, 0, 0, 0, 0, 0, 7},
        {0, 0, 7, 0, 0, 0, 3, 0, 0}
    };
    int original[9][9];
    copyBoard(board, original);

    runTest("Difficult puzzle is a valid board", isBoardValid(board));

    recursionCalls = 0;
    const auto start = chrono::steady_clock::now();
    const bool result = solveSudoku(board);
    const auto end = chrono::steady_clock::now();
    const auto elapsed = chrono::duration_cast<chrono::milliseconds>(end - start).count();

    cout << "\n[PERFORMANCE] Difficult Puzzle\n";
    cout << "Time taken: " << elapsed << " milliseconds\n";
    cout << "Recursion calls: " << recursionCalls << "\n\n";

    runTest(
        "Difficult puzzle is solved correctly",
        result && isSolved(board) && preservesClues(original, board)
    );
}

void testInvalidBoards() {
    int rowDuplicate[9][9] = {};
    rowDuplicate[0][0] = 1;
    rowDuplicate[0][4] = 1;

    int columnDuplicate[9][9] = {};
    columnDuplicate[0][0] = 1;
    columnDuplicate[4][0] = 1;

    int boxDuplicate[9][9] = {};
    boxDuplicate[0][0] = 1;
    boxDuplicate[1][1] = 1;

    int valueTooLarge[9][9] = {};
    valueTooLarge[4][4] = 10;

    int negativeValue[9][9] = {};
    negativeValue[4][4] = -1;

    // Same kinds of duplicates, placed in the far corner.
    int cornerRowDuplicate[9][9] = {};
    cornerRowDuplicate[8][0] = 7;
    cornerRowDuplicate[8][8] = 7;

    int cornerColumnDuplicate[9][9] = {};
    cornerColumnDuplicate[0][8] = 7;
    cornerColumnDuplicate[8][8] = 7;

    int cornerBoxDuplicate[9][9] = {};
    cornerBoxDuplicate[6][6] = 7;
    cornerBoxDuplicate[8][8] = 7;

    runTest("Duplicate in a row is rejected", !isBoardValid(rowDuplicate));
    runTest("Duplicate in a column is rejected", !isBoardValid(columnDuplicate));
    runTest("Duplicate in a 3x3 box is rejected", !isBoardValid(boxDuplicate));
    runTest("Value greater than 9 is rejected", !isBoardValid(valueTooLarge));
    runTest("Negative value is rejected", !isBoardValid(negativeValue));
    runTest(
        "Duplicate in the last row is rejected",
        !isBoardValid(cornerRowDuplicate)
    );
    runTest(
        "Duplicate in the last column is rejected",
        !isBoardValid(cornerColumnDuplicate)
    );
    runTest(
        "Duplicate in the bottom-right box is rejected",
        !isBoardValid(cornerBoxDuplicate)
    );
}


void testSolverRejectsInvalidInitialBoard() {
    int board[9][9] = {
        {5, 3, 4, 6, 7, 8, 9, 1, 2},
        {6, 7, 2, 1, 9, 5, 3, 4, 8},
        {1, 9, 8, 3, 4, 2, 5, 6, 7},
        {8, 5, 9, 7, 6, 1, 4, 2, 3},
        {4, 2, 6, 8, 5, 3, 7, 9, 1},
        {7, 1, 3, 9, 2, 4, 8, 5, 6},
        {9, 6, 1, 5, 3, 7, 2, 8, 4},
        {2, 8, 7, 4, 1, 9, 6, 3, 5},
        {3, 4, 5, 2, 8, 6, 1, 7, 9}
    };
    board[0][1] = 5;  // Duplicate 5 in the first row.

    int original[9][9];
    copyBoard(board, original);

    runTest(
        "Solver rejects an invalid, already-filled board",
        !isBoardValid(board) && !solveSudoku(board) &&
            boardsEqual(board, original)
    );
}

void testSolverRejectsPartiallyFilledInvalidBoard() {
    int board[9][9] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    // Introduce a duplicate in the first row.
    board[0][2] = 5;

    int original[9][9];
    copyBoard(board, original);

    const bool initiallyValid = isBoardValid(board);
    const bool result = solveSudoku(board);

    runTest(
        "Solver rejects a partially filled invalid board",
        !initiallyValid && !result && boardsEqual(board, original)
    );
}

void testUnsolvableBoardAndRestoration() {
    // This board has no duplicate clues, but it has no valid solution.
    int board[9][9] = {
        {5, 3, 4, 0, 0, 8, 9, 1, 2},
        {6, 0, 0, 1, 9, 5, 3, 4, 8},
        {1, 9, 0, 0, 4, 0, 5, 6, 7},
        {0, 5, 0, 7, 6, 0, 4, 0, 3},
        {4, 2, 6, 0, 5, 3, 7, 9, 1},
        {7, 0, 0, 9, 2, 0, 8, 5, 6},
        {9, 0, 0, 5, 7, 0, 2, 8, 4},
        {2, 0, 0, 4, 1, 9, 6, 3, 5},
        {3, 0, 5, 2, 8, 6, 1, 7, 9}
    };
    int original[9][9];
    copyBoard(board, original);

    const bool initiallyValid = isBoardValid(board);
    const bool result = solveSudoku(board);

    runTest("Unsolvable test board has no duplicate clues", initiallyValid);
    runTest("Unsolvable board returns false", !result);
    runTest(
        "Board is restored after an unsuccessful solve",
        boardsEqual(board, original)
    );
}

void testDeadEndBoard() {
    // Row 0 holds 1..8, so [0][8] must be 9, but column 8 already has a 9.
    int board[9][9] = {};
    for (int col = 0; col < 8; ++col) {
        board[0][col] = col + 1;
    }
    board[4][8] = 9;

    int original[9][9];
    copyBoard(board, original);

    const bool initiallyValid = isBoardValid(board);
    const bool result = solveSudoku(board);

    runTest(
        "Dead-end board is valid but unsolvable and restored",
        initiallyValid && !result && boardsEqual(board, original)
    );
}

void testMultipleSolutions() {
    // A puzzle with only one clue has multiple possible completed grids.
    int board[9][9] = {};
    board[0][0] = 5;

    const bool result = solveSudoku(board);

    runTest(
        "Puzzle with multiple possible solutions produces a valid solution",
        result && isSolved(board) && board[0][0] == 5
    );
}

}  // namespace

int main() {
    cout << "========== SUDOKU TESTS ==========\n\n";

    testAlreadySolvedBoard();
    testEmptyBoard();
    testEasyPuzzle();
    testDifficultPuzzle();
    testInvalidBoards();
    testSolverRejectsInvalidInitialBoard();
    testSolverRejectsPartiallyFilledInvalidBoard();
    testUnsolvableBoardAndRestoration();
    testDeadEndBoard();
    testMultipleSolutions();

    cout << "\n========== TEST SUMMARY ==========\n";
    cout << "Passed: " << testsPassed << '\n';
    cout << "Failed: " << testsFailed << '\n';
    cout << "Total:  " << testsPassed + testsFailed << '\n';

    return testsFailed == 0 ? 0 : 1;
}