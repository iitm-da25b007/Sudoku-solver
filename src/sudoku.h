#ifndef SUDOKU_H
#define SUDOKU_H

#include <vector>

// Display the Sudoku board
void printBoard(int board[9][9]);

// Check whether the given board is valid
bool isBoardValid(int board[9][9]);

// Check whether placing a number is valid
bool isValid(int board[9][9], int row, int col, int num);

// Find an empty cell
bool findEmptyCell(int board[9][9], int &row, int &col);

// Get valid candidates using Least Constraining Value (LCV)
std::vector<int> getLCV(int board[9][9], int row, int col);

// Check whether assigning a number satisfies forward checking
bool forwardChecking(int board[9][9], int row, int col);

// Solve Sudoku using backtracking with heuristics
bool solveSudoku(int board[9][9]);

extern long long recursionCalls;

#endif
