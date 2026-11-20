# Sudoku Solver

A Sudoku Solver implemented in C++ using the **Backtracking Algorithm** to solve standard 9×9 Sudoku puzzles.

## Features
- Solves Sudoku puzzles using recursion and backtracking.
- Validates rows, columns, and 3×3 subgrids.
- Detects puzzles with no valid solution.

## Compilation

```bash
g++ -std=c++11 src/main.cpp src/sudoku.cpp -o sudoku
```

## Run

```bash
./sudoku
```