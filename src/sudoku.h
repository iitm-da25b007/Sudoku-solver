#ifndef SUDOKU_H
#define SUDOKU_H

// Display the Sudoku board
void printBoard(int board[9][9]);

// Check whether placing a number is valid
bool isValid(int board[9][9], int row, int col, int num);

// Find an empty cell
bool findEmptyCell(int board[9][9], int &row, int &col);

// Solve Sudoku using backtracking
bool solveSudoku(int board[9][9]);

// Checks whether given board is valid
bool isBoardValid(int board[9][9]);

#endif
