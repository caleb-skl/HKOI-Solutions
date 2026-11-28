# C602 — Sudoku Puzzle

Source: https://judge.hkoi.org/task/C602 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Solve a 9 × 9 Sudoku puzzle: fill every cell with a digit 1–9 so that each digit occurs exactly once in each row, each column and each 3 × 3 region. Some cells are given; it is guaranteed that the puzzle has a unique solution.

## Input

The input consists of 9 lines, each containing 9 digits separated by a single space. Empty cells are represented by 0.

## Output

Output 9 lines, each containing 9 digits separated by a single space: the solved puzzle.

## Samples

Sample 1 input:
```
8 4 6 0 0 1 0 0 0
0 5 0 0 4 0 0 0 0
0 0 7 6 0 0 0 4 3
0 9 8 0 2 0 0 6 0
0 0 0 7 0 4 0 0 0
0 3 0 0 8 0 7 2 0
4 2 0 0 0 7 5 0 0
0 0 0 0 1 0 0 9 0
0 0 0 4 0 0 2 3 7
```
Sample 1 output:
```
8 4 6 3 7 1 9 5 2
3 5 2 9 4 8 6 7 1
9 1 7 6 5 2 8 4 3
7 9 8 5 2 3 1 6 4
2 6 1 7 9 4 3 8 5
5 3 4 1 8 6 7 2 9
4 2 9 8 3 7 5 1 6
6 7 3 2 1 5 4 9 8
1 8 5 4 6 9 2 3 7
```

## Constraints

The puzzle is guaranteed to have a unique solution.

## Notes

Backtracking that always branches on the empty cell with the fewest legal digits (minimum-remaining-values heuristic); this solves ordinary newspaper-grade puzzles essentially instantly. (The page's Output section says "if the puzzle has a solution", although the statement guarantees a unique solution.)

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
