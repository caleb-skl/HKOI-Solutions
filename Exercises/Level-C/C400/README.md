# C400 — Grid Walking

Source: https://judge.hkoi.org/task/C400 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are given a grid of size N × M. You start at the top-left cell (1, 1) and want to reach the bottom-right cell (N, M) in exactly 10000 steps. In one step, you can move to one of the four orthogonally adjacent cells, staying within the grid at all times. You may visit cells more than once. Is it possible?

Hint (from the page): colour the grid like a chessboard — each step moves you to a cell of the opposite colour.

## Input

The input contains two integers N and M.

## Output

Output `Yes` if it is possible to reach (N, M) from (1, 1) in exactly 10000 steps, or `No` otherwise.

## Samples

Sample 1 input:
```
2 3
```
Sample 1 output:
```
No
```

## Constraints

1 ≤ N, M ≤ 100.

## Notes

Each step flips the chessboard colour, so after 10000 (even) steps you are on the starting colour; the target (N, M) has the starting colour exactly when (N − 1) + (M − 1) is even. Any shortest path has that length, and extra steps can always be wasted in pairs by stepping to a neighbouring cell and back — possible whenever the grid has at least 2 cells. The 1 × 1 grid admits no move at all, so it is impossible there.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
