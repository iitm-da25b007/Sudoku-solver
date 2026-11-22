#include<iostream>
#include<cstdlib>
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
        cin >> row;
        while (row!=0){
            if (row<0 || row>9){
                clearScreen();
                cout << "Invalid input\n";
                printBoard(board);
                cout << "Enter row number (0 to stop): ";
                cin >> row;
            } else {
                int col;
                cout << "Enter column number (0 to stop): ";
                cin >> col;
                while (col!=0){
                    if (col<0 || col>9){
                        clearScreen();
                        cout << "Invalid input\n";
                        printBoard(board);
                        cout << "Enter row number (0 to stop): " << row << endl;
                        cout << "Enter column number (0 to stop): ";
                        cin >> col;
                    } else{
                        cout << "Enter number to be setted (0 to clear cell): ";
                        int num;
                        cin >> num;
                        if (num >= 0 && num <= 9){
                            board[row-1][col-1] = num;
                            clearScreen();
                            printBoard(board);
                            cout << "Enter row number (0 to stop): " << row << endl;
                            cout << "Enter column number (0 to stop): ";
                            cin >> col;
                        } else {
                            clearScreen();
                            cout << "Invalid input\n";
                            printBoard(board);
                            cout << "Enter row number (0 to stop): " << row << endl;
                            cout << "Enter column number (0 to stop): " << col << endl; 
                        }

                    }
                }
                clearScreen();
                printBoard(board);
                cout << "Enter row number (0 to stop): ";
                cin >> row;
            }
        }
    }

    bool solve = solveSudoku(board);
    if (solve){
        printBoard(board);
    } else {
        cout << "No solution exists\n";
    }
    return 0;
}