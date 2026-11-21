#include<iostream>
#include "sudoku.h"
using namespace std;

void printBoard(int board[9][9]){
    for (int i = 0; i < 9; i++){
        if (i % 3 == 0 && i != 0) {
            cout << "------+-------+------\n";
        }

        for (int j = 0; j < 9; j++){
            if (j % 3 == 0 && j != 0) {
                cout << "| ";
            }

            if (board[i][j] > 0 && board[i][j] <= 9){
                cout << board[i][j] << " ";
            } else {
                cout << ". ";
            }
        }
        cout << "\n";
    }
}

bool findEmptyCell(int board[9][9], int &row, int &col){
    for (int i = 0; i < 9; i++){
        for (int j = 0; j < 9; j++){
            if (board[i][j]==0){
                row = i;
                col = j;
                return true;
            }
        }
    }
    return false;
}

bool isValid(int board[9][9], int row, int col, int num){
    for (int i = 0; i < 9; i++){
        if (board[row][i]==num){
            return false;
        }
        if (board[i][col]==num){
            return false;
        }
    }
    int startRow = (row / 3) * 3;
    int startCol = (col / 3) * 3;
    for (int i = startRow; i < startRow + 3; i++){
        for (int j = startCol; j < startCol + 3; j++){
            if (board[i][j]==num){
                return false;
            }
        }
    }
    return true;
}

bool solveSudoku(int board[9][9]){
    int empty_r, empty_c;
    bool solved = findEmptyCell(board, empty_r, empty_c);
    if (!solved){
        return true;
    }
    for (int num = 1; num < 10; num++){
        bool check = isValid(board, empty_r, empty_c, num);
        if (check){
            board[empty_r][empty_c] = num;
            bool works = solveSudoku(board);
            if (!works){
                board[empty_r][empty_c] = 0;
            } else {
                return true;
            }
        }
    }
    return false;
}