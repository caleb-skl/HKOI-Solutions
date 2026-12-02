# M1733 Building on Fire

Source: [HKOI Online Judge — M1733](https://judge.hkoi.org/task/M1733) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Spiderman starts at floor K+1 at time 0 and moves at most one floor per time unit. Person i jumps from floor x_i at time t_i (times non-decreasing, M ≤ 10⁶); if he is at floor y ≤ x_i at that moment, the person loses x_i − y_i health points. Minimise the total loss. (The statement never forbids descending below K+1; the optimum never needs to, since all x_i ≥ K+1.)

Samples: three jumps from floor 5 at times 0, 2, 4 with K = 1 → 4; a staircase instance → 0.

## Answer

[solution.cpp](solution.cpp). Maximise Σ y_i subject to y_i ≤ x_i and |y_i − y_j| ≤ |t_i − t_j|. The feasible set is closed under pointwise maximum, and the pointwise maximum is y*_i = min((K+1) + t_i, min_j (x_j + |t_i − t_j|)), evaluated for all i in O(M) with a prefix minimum of x_j − t_j and a suffix minimum of x_j + t_j. The answer is Σ x_i − Σ y*_i. Verified on both samples and 150 random small instances against a position DP.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
