# M1126 Density Index

Source: [HKOI Online Judge — M1126](https://judge.hkoi.org/task/M1126) · Standard I/O · Time limit 2.000 s · Memory limit 256 MB.

## Problem

Given N points (x_i, y_i), print the sum over all unordered pairs of distinct points of the squared Euclidean distance (x_i − x_j)² + (y_i − y_j)². (1 ≤ N ≤ 10^6; −10^9 ≤ x_i, y_i ≤ 10^9.)

Sample: points (1, 1), (1, −1), (−2, 1), (−3, −2) → `78` (the six pair distances squared are 4, 9, 25, 13, 17, 10).

## Answer

[solution.cpp](solution.cpp). The pair sum factorises: Σ_{i<j} (x_i − x_j)² = N·Σx² − (Σx)², and likewise for y, so one pass suffices. With the given bounds the exact result reaches ~10^30 — far beyond 64 bits, and the statement gives no modulo — so the sums are accumulated in `__int128` and printed in decimal. Validated against direct pairwise computation on 100 random small instances (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
