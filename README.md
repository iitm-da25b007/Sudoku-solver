# Sudoku Solver

A Sudoku solver implemented in C++ that solves standard 9×9 Sudoku
puzzles using **backtracking and constraint-solving heuristics**.

## Features

-   Solves standard 9×9 Sudoku puzzles using recursion and backtracking.
-   Validates the initial board and checks that moves do not violate
    Sudoku rules.
-   Uses **Minimum Remaining Values (MRV)** to choose the next empty
    cell with the fewest valid candidates.
-   Uses **Least Constraining Value (LCV)** to try candidates that
    restrict neighbouring cells the least.
-   Applies **forward checking** to detect dead ends early and reduce
    unnecessary search.
-   Reports whether the board is invalid or has no solution.

## How to Use

When the program starts with an empty board, enter the row, column, and
number for each cell:

-   **Row:** Enter a value from `1` to `9`. Enter `0` to stop entering
    values and solve the board.
-   **Column:** Enter a value from `1` to `9`. Enter `0` to finish the
    current row-entry sequence and choose another row.
-   **Number:** Enter a value from `1` to `9` to place it, or `0` to
    clear the selected cell.
-   Moves that conflict with the existing Sudoku board are rejected.

The program then checks the board and attempts to solve it. It displays
the solved board if a solution is found.

## Solving Strategy

The solver combines backtracking with three heuristics:

1.  **MRV (Minimum Remaining Values):** Selects the empty cell with the
    fewest available candidates, helping expose conflicts early.
2.  **LCV (Least Constraining Value):** Tries values that leave the
    largest number of options for other empty cells.
3.  **Forward Checking:** After placing a value, checks related empty
    cells for at least one valid candidate. If a cell has no candidate,
    the solver backtracks immediately.

The initial board is validated before the recursive solving process
begins.

## Compilation

From the project root, compile the source files:

``` bash
g++ -std=c++20 src/main.cpp src/sudoku.cpp -o sudoku
```

## Run

On Linux or macOS:

``` bash
./sudoku
```

On Windows:

``` bash
sudoku.exe
```

**Note:** The current screen-clearing implementation uses
`system("cls")`, which is intended for Windows terminals.
