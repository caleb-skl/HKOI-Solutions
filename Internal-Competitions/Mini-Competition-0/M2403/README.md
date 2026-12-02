# M2403 Love Potion

Source: [HKOI Online Judge — M2403](https://judge.hkoi.org/task/M2403) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

N perfumes (N ≤ 5×10⁵) have duration T_i and power A_i. Applying perfume i at integer time s makes it effective over [s, s+T_i−1]; at most one application per time unit, each perfume at most once. Maximise the total power effective at any single time unit.

Samples: (1,4) (1,5) (2,6) (6,2) → 13; five perfumes with T=3 and A = 2,6,5,3,8 → 19; (1,4) (1,4) (7,4) (10,4) → 12.

## Answer

[solution.cpp](solution.cpp). Fix the target time as 0: perfume i must start at s ∈ [−T_i+1, 0], i.e. occupy a distinct slot u = −s ∈ [0, T_i−1]. Only slots 0..N−1 can matter (compress any feasible assignment by rank), so this is weighted unit-job scheduling with deadlines T_i: process perfumes by decreasing A and give each the largest free slot ≤ min(T_i, N)−1 via a DSU "largest free slot" structure. Verified against subset brute force on random cases; all samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
