# M23BJ Just a Math Puzzle

Source: [HKOI Online Judge — M23BJ](https://judge.hkoi.org/task/M23BJ) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Fill an N × M grid with non-negative integers so that row i sums to R_i and column j sums to C_j (1 ≤ N, M ≤ 10⁵ with N × M ≤ 10⁵; 0 ≤ R_i, C_j ≤ 10⁹). Output "YES" and any valid filling, or "NO" if none exists.

Samples: R = (6, 14, 3), C = (9, 10, 4) → YES with e.g. rows (3 0 3 / 3 10 1 / 3 0 0); N = 1, M = 3, R = (10), C = (3, 3, 3) → NO.

## Answer

[solution.cpp](solution.cpp). With no per-cell cap, a filling exists if and only if Σ R_i = Σ C_j: the greedy northwest-corner fill A[i][j] = min(remaining R_i, remaining C_j) always succeeds when the totals agree, because at the start of each row the remaining column total equals the remaining row total, which is at least that row's sum. Verified on both samples and 200 random instances (verdict plus row/column sums and non-negativity of every produced matrix).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
