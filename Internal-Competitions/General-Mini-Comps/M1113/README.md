# M1113 Grid Cipher

Source: [HKOI Online Judge — M1113](https://judge.hkoi.org/task/M1113) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

An N×M grid of letters A–Z and '.' is given, together with a key of N×M−1 moves (each a row movement and a column movement). Following the moves from the starting cell visits every cell exactly once; reading the cells in order gives the deciphered string, which is printed as a single line. (N, M ≤ 1000, N×M ≤ 10^5.)

The statement never says what the starting cell is. It is forced by the moves: with prefix sums P_0 = (0, 0), P_t = the sum of the first t moves, the visited cells are start + P_t, and because every cell of the grid is visited, the least visited row and column must both be 0 — so start = (−min prefix row, −min prefix column).

Sample: the 3×4 grid

```
AS.O
HEII
.KYS
```

with the 11 printed moves gives prefix minima (−1, 0), so the walk starts at row 2, column 1 (the 'H', matching the arrows in the statement's picture) and reads `HKOI.IS.EASY`.

## Answer

[solution.cpp](solution.cpp). Compute the move prefix sums, derive the start from their minima, then walk and output the grid letters in visit order. Validated on 100 random Hamiltonian paths over small grids (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
