#include <iostream>
#include "sudoku.h"
#include <set>
#include <vector>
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

bool findEmptyCell(int board[9][9], int &row, int &col) {
    vector<vector<int>> empty_cells{};
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == 0) {
                empty_cells.push_back({i, j, 0});
            }
        }
    }

    if (empty_cells.size() == 0) {
        return false;
    }

    for (auto &cell : empty_cells) {
        int r = cell[0];
        int c = cell[1];

        for (int num = 1; num < 10; num++) {
            if (isValid(board, r, c, num)) {
                cell[2]++;
            }
        }
    }

    int lowest = 10;

    for (auto cell : empty_cells) {
        int r = cell[0];
        int c = cell[1];

        if (cell[2] == 0) {
            row = r;
            col = c;
            return true;
        }

        if (cell[2] < lowest) {
            row = r;
            col = c;
            lowest = cell[2];
        }
    }

    return true;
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

bool isBoardValid(int board[9][9]) {
    for (int j = 0; j < 9; j++) {
        set<int> r_set;
        set<int> c_set;

        for (int i = 0; i < 9; i++) {
            if (board[j][i] < 0 || board[j][i] > 9 ||
                board[i][j] < 0 || board[i][j] > 9) {
                return false;
            }

            if (board[j][i] != 0) {
                if (r_set.count(board[j][i])) {
                    return false;
                }
                r_set.insert(board[j][i]);
            }

            if (board[i][j] != 0) {
                if (c_set.count(board[i][j])) {
                    return false;
                }
                c_set.insert(board[i][j]);
            }
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            set<int> box_set;

            for (int row = i * 3; row < i * 3 + 3; row++) {
                for (int col = j * 3; col < j * 3 + 3; col++) {

                    if (board[row][col] != 0) {
                        if (box_set.count(board[row][col])) {
                            return false;
                        }
                        box_set.insert(board[row][col]);
                    }
                }
            }
        }
    }

    return true;
}