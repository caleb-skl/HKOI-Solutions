# M2303 Valentine Printer

Source: [HKOI Online Judge — M2303](https://judge.hkoi.org/task/M2303) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

A printer head starts at any column of row 1 and moves only down/left/right; all `#` cells of a row must be printed before it descends. Minimise the number of moves (R × C ≤ 10⁶).

Sample: a 5×3 pattern → 10.

## Answer

[solution.cpp](solution.cpp). Only each row's `#` span [l_i, r_i] matters. DP over rows containing `#`: dp ending at the span's left or right end; entering a row at column c and finishing at the left end costs min(|c − r| + (r − l), |c − l| + 2(r − l)) (symmetrically for the right end), plus the row distance descended. The first `#` row can be entered at any column, costing just its span plus the descent from row 1. Verified against constrained BFS on tiny grids; the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
