# M26A1 Create a Maze

Source: [HKOI Online Judge — M26A1](https://judge.hkoi.org/task/M26A1) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Special Topics (statement credited to Codeforces).

## Problem

Construct an n × m maze (1 ≤ n, m ≤ 200) with at most 2500 locked doors such that the number of monotone (down/right) paths from (1, 1) to (n, m) is exactly T (1 ≤ T ≤ 10¹⁸). Input gives the subtask number B and T; any valid maze is accepted (special judge), with subtask 2 partially scored by maze size and lock count.

Samples: T = 3 is realised by an open 3 × 2 grid; T = 4 by a 4 × 3 grid with 3 locked doors.

## Answer

[solution.cpp](solution.cpp). A diagonal band does the work: locking the down door (i, i+2) → (i+1, i+2) and the right door (i+2, i) → (i+2, i+1) forces the off-diagonal band cells to equal the diagonal, so the diagonal doubles each step, d_i = 2^{i−1}. For a power of two the band alone on a (p+1) × (p+1) grid suffices. In general, on a 62 × 62 grid, each set bit p of T opens a corridor along row p+1 that carries 2^p rightwards (doors from above locked) into the last column, which accumulates exactly the selected powers; unselected rows have their door into the last column locked. Worst-case lock count is under 2000. Verified by a special-judge simulation (full path-count DP) on both samples and 42 values of T including 1, 10¹⁸, 10¹⁸ − 1 and powers of two.

---
*Statement summarised from the task page. Copyright Codeforces / Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
