# M1124 Unlock the Treasure

Source: [HKOI Online Judge — M1124](https://judge.hkoi.org/task/M1124) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

An N×M grid of '.' (free) and '#' (obstacle). Starting at (x0, y0), visit K chests at (x_i, y_i) in the given input order. Each move goes to one of the 8 neighbouring cells: an orthogonal step costs 1, a diagonal step costs √2, and '#' cells cannot be entered. Output the total shortest-path distance start → chest 1 → … → chest K, to 2 decimal places. Here x is the row and y the column. (N, M ≤ 100; K ≤ 10.)

Sample: the 3×4 grid

```
....
##..
....
```

with start (1, 1) and chests (3, 1), (1, 3), (3, 4) → `10.66` (leg distances 2+2√2, 2+√2 and 1+√2).

## Answer

[solution.cpp](solution.cpp). One Dijkstra run per leg over the grid with the 8-direction moves. The statement does not say whether a diagonal step may cut the corner of a '#' cell, but the sample proves it may: the optimal legs use the diagonals (1,2)→(2,3) and (2,3)→(3,2) past the '#' at (2,2), and forbidding corner-cutting would give 12.41, not 10.66 — so diagonals are blocked only by their target cell. The statement also does not cover unreachable chests; the total is printed rounded to 2 decimal places. Validated against an independent Python Dijkstra on 60 random grids (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
