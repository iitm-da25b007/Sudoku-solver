#include<iostream>
#include <cstdlib>
#include "sudoku.h"
using namespace std;

bool isBoardEmpty(int board[9][9]) {
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            if (board[row][col] != 0) {
                return false;
            }
        }
    }
    return true;
}

void clearScreen() {
    system("cls");
}

int board[9][9] = {0};

// Predefined board (uncomment and change to use it directly)
// int board[9][9] = {
//     {5,3,0,0,7,0,0,0,0},
//     {6,0,0,1,9,5,0,0,0},
//     {0,9,8,0,0,0,0,6,0},
//     {8,0,0,0,6,0,0,0,3},
//     {4,0,0,8,0,3,0,0,1},
//     {7,0,0,0,2,0,0,0,6},
//     {0,6,0,0,0,0,2,8,0},
//     {0,0,0,4,1,9,0,0,5},
//     {0,0,0,0,8,0,0,7,9}
// };

int main(){
    if (isBoardEmpty(board)) {
        printBoard(board);

        cout << "Enter row number (0 to stop): ";
        int row;
        if (!(cin >> row)) {
            cout << "Invalid input! Please enter a number.\n";
            return 1;
        }

        while (row != 0) {
            if (row < 0 || row > 9) {
                clearScreen();
                cout << "Invalid row number\n";
                printBoard(board);
                cout << "Enter row number (0 to stop): ";
                if (!(cin >> row)) {
                    cout << "Invalid input! Please enter a number.\n";
                    return 1;
                }
            } else {
                int col;
                cout << "Enter column number (0 to stop): ";
                if (!(cin >> col)) {
                    cout << "Invalid input! Please enter a number.\n";
                    return 1;
                }

                while (col != 0) {
                    if (col < 0 || col > 9) {
                        clearScreen();
                        cout << "Invalid column number\n";
                        printBoard(board);
                        cout << "Enter row number (0 to stop): " << row << endl;
                        cout << "Enter column number (0 to stop): ";
                        if (!(cin >> col)) {
                            cout << "Invalid input! Please enter a number.\n";
                            return 1;
                        }
                    } 
                    else {
                        cout << "Enter number (0 to clear cell): ";
                        int num;
                        if (!(cin >> num)) {
                            cout << "Invalid input! Please enter a number.\n";
                            return 1;
                        }

                        if (num >= 0 && num <= 9) {
                            if (num == 0) {
                                board[row - 1][col - 1] = 0;
                            } else {
                                int oldValue = board[row - 1][col - 1];
                                board[row - 1][col - 1] = 0;

                                if (isValid(board, row - 1, col - 1, num)) {
                                    board[row - 1][col - 1] = num;
                                } 
                                else {
                                    board[row - 1][col - 1] = oldValue;

                                    clearScreen();
                                    cout << "Invalid move! Number conflicts with Sudoku rules.\n";
                                    printBoard(board);

                                    cout << "Enter row number (0 to stop): " << row << endl;
                                    cout << "Enter column number (0 to stop): " << col << endl;
                                    continue;
                                }
                            }

                            clearScreen();
                            printBoard(board);

                            cout << "Enter row number (0 to stop): " << row << endl;
                            cout << "Enter column number (0 to stop): ";
                            if (!(cin >> col)) {
                                cout << "Invalid input! Please enter a number.\n";
                                return 1;
                            }
                        } 
                        else {
                            clearScreen();
                            cout << "Invalid number! Enter a number between 0 and 9.\n";
                            printBoard(board);

                            cout << "Enter row number (0 to stop): " << row << endl;
                            cout << "Enter column number (0 to stop): " << col << endl;
                        }
                    }
                }

                clearScreen();
                printBoard(board);

                cout << "Enter row number (0 to stop): ";
                if (!(cin >> row)) {
                    cout << "Invalid input! Please enter a number.\n";
                    return 1;
                }
            }
        }
    }

    if (!isBoardValid(board)) {
        cout << "Invalid Sudoku board!" << endl;
    }
    else if (solveSudoku(board)) {
        cout << "Sudoku solved!" << endl;
        printBoard(board);
    }
    else {
        cout << "No solution exists!" << endl;
    }
    return 0;
}