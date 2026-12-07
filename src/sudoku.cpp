#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

#include "sudoku.h"
using namespace std;

long long recursionCalls = 0;

namespace {
constexpr int kGridSize = 9;
constexpr int kBoxSize = 3;

bool hasCandidate(int board[kGridSize][kGridSize], int row, int col) {
    for (int num = 1; num <= kGridSize; ++num) {
        if (isValid(board, row, col, num)) {
            return true;
        }
    }
    return false;
}
}

void printBoard(int board[kGridSize][kGridSize]) {
    for (int row = 0; row < kGridSize; ++row) {
        if (row != 0 && row % kBoxSize == 0) {
            cout << "------+-------+------\n";
        }

        for (int col = 0; col < kGridSize; ++col) {
            if (col != 0 && col % kBoxSize == 0) {
                cout << "| ";
            }

            if (board[row][col] >= 1 && board[row][col] <= kGridSize) {
                cout << board[row][col] << ' ';
            } else {
                cout << ". ";
            }
        }

        cout << '\n';
    }
}

bool isBoardValid(int board[kGridSize][kGridSize]) {
    for (int i = 0; i < kGridSize; ++i) {
        bool rowSeen[kGridSize + 1] = {};
        bool colSeen[kGridSize + 1] = {};

        for (int j = 0; j < kGridSize; ++j) {
            const int rowValue = board[i][j];
            const int colValue = board[j][i];

            if (rowValue < 0 || rowValue > kGridSize ||
                colValue < 0 || colValue > kGridSize) {
                return false;
            }

            if (rowValue != 0) {
                if (rowSeen[rowValue]) {
                    return false;
                }
                rowSeen[rowValue] = true;
            }

            if (colValue != 0) {
                if (colSeen[colValue]) {
                    return false;
                }
                colSeen[colValue] = true;
            }
        }
    }

    for (int boxRow = 0; boxRow < kBoxSize; ++boxRow) {
        for (int boxCol = 0; boxCol < kBoxSize; ++boxCol) {
            bool boxSeen[kGridSize + 1] = {};
            const int startRow = boxRow * kBoxSize;
            const int startCol = boxCol * kBoxSize;

            for (int row = startRow; row < startRow + kBoxSize; ++row) {
                for (int col = startCol; col < startCol + kBoxSize; ++col) {
                    const int value = board[row][col];
                    if (value != 0) {
                        if (boxSeen[value]) {
                            return false;
                        }
                        boxSeen[value] = true;
                    }
                }
            }
        }
    }

    return true;
}

bool findEmptyCell(int board[kGridSize][kGridSize], int& row, int& col) {
    int lowestCandidateCount = kGridSize + 1;
    bool foundEmptyCell = false;

    for (int r = 0; r < kGridSize; ++r) {
        for (int c = 0; c < kGridSize; ++c) {
            if (board[r][c] != 0) {
                continue;
            }

            foundEmptyCell = true;
            int candidateCount = 0;
            for (int num = 1; num <= kGridSize; ++num) {
                if (isValid(board, r, c, num)) {
                    ++candidateCount;
                }
            }

            if (candidateCount == 0) {
                row = r;
                col = c;
                return true;
            }

            if (candidateCount < lowestCandidateCount) {
                lowestCandidateCount = candidateCount;
                row = r;
                col = c;
            }
        }
    }

    return foundEmptyCell;
}

bool isValid(int board[kGridSize][kGridSize], int row, int col, int num) {
    for (int i = 0; i < kGridSize; ++i) {
        if (board[row][i] == num || board[i][col] == num) {
            return false;
        }
    }

    const int startRow = (row / kBoxSize) * kBoxSize;
    const int startCol = (col / kBoxSize) * kBoxSize;

    for (int r = startRow; r < startRow + kBoxSize; ++r) {
        for (int c = startCol; c < startCol + kBoxSize; ++c) {
            if (board[r][c] == num) {
                return false;
            }
        }
    }
    return true;
}

vector<int> getLCV(
    int board[kGridSize][kGridSize], int row, int col
) {
    vector<int> validCandidates;

    for (int num = 1; num <= kGridSize; ++num) {
        if (isValid(board, row, col, num)) {
            validCandidates.push_back(num);
        }
    }

    vector<pair<int, int>> candidateScores;

    for (int candidate : validCandidates) {
        int affectedCellCount = 0;

        for (int c = 0; c < kGridSize; ++c) {
            if (c != col && board[row][c] == 0 &&
                isValid(board, row, c, candidate)) {
                ++affectedCellCount;
            }
        }

        for (int r = 0; r < kGridSize; ++r) {
            if (r != row && board[r][col] == 0 &&
                isValid(board, r, col, candidate)) {
                ++affectedCellCount;
            }
        }

        const int startRow = (row / kBoxSize) * kBoxSize;
        const int startCol = (col / kBoxSize) * kBoxSize;

        for (int r = startRow; r < startRow + kBoxSize; ++r) {
            for (int c = startCol; c < startCol + kBoxSize; ++c) {
                if (r == row || c == col || board[r][c] != 0) {
                    continue;
                }

                if (isValid(board, r, c, candidate)) {
                    ++affectedCellCount;
                }
            }
        }

        candidateScores.push_back({affectedCellCount, candidate});
    }

    sort(candidateScores.begin(), candidateScores.end());

    vector<int> orderedCandidates;
    for (const auto& score : candidateScores) {
        orderedCandidates.push_back(score.second);
    }

    return orderedCandidates;
}

bool forwardChecking(
    int board[kGridSize][kGridSize], int row, int col
) {
    for (int i = 0; i < kGridSize; ++i) {
        if (board[row][i] == 0 && !hasCandidate(board, row, i)) {
            return false;
        }

        if (board[i][col] == 0 && !hasCandidate(board, i, col)) {
            return false;
        }
    }

    const int startRow = (row / kBoxSize) * kBoxSize;
    const int startCol = (col / kBoxSize) * kBoxSize;

    for (int r = startRow; r < startRow + kBoxSize; ++r) {
        for (int c = startCol; c < startCol + kBoxSize; ++c) {
            if (r == row || c == col || board[r][c] != 0) {
                continue;
            }

            if (!hasCandidate(board, r, c)) {
                return false;
            }
        }
    }

    return true;
}

namespace {
bool solveSudokuHelper(int board[kGridSize][kGridSize]) {
    ++recursionCalls;
    int emptyRow;
    int emptyCol;

    if (!findEmptyCell(board, emptyRow, emptyCol)) {
        return true;
    }

    const vector<int> candidates =
        getLCV(board, emptyRow, emptyCol);

    for (int num : candidates) {
        board[emptyRow][emptyCol] = num;

        if (!forwardChecking(board, emptyRow, emptyCol)) {
            board[emptyRow][emptyCol] = 0;
            continue;
        }

        if (solveSudokuHelper(board)) {
            return true;
        }

        board[emptyRow][emptyCol] = 0;
    }

    return false;
}
}  // namespace

bool solveSudoku(int board[kGridSize][kGridSize]) {
    if (!isBoardValid(board)) {
        return false;
    }

    return solveSudokuHelper(board);
}