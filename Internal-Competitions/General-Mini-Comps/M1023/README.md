# M1023 Seating Plan

Source: [HKOI Online Judge — M1023](https://judge.hkoi.org/task/M1023) · Standard I/O · Time limit 2.000 s · Memory limit 256 MB.

## Problem

N distinct positions x_i are given on a line. Choose exactly K of them to maximise the smallest distance between any two adjacent chosen positions (adjacent in sorted order). Print that maximum distance. Input: N K, then the N positions. (1 ≤ N ≤ 100,000; 1 ≤ K ≤ N; 0 ≤ x_i ≤ 10^9.)

Sample: positions 1, 9, 15, 21, 30, 25, 17 with K = 3 → `14` (choose 1, 15, 30: gaps 14 and 15).

## Answer

[solution.cpp](solution.cpp). The classic "aggressive cows" binary search: sort the positions, then for a candidate gap d a greedy scan (take the leftmost position, then repeatedly the first position at least d beyond the last taken) decides whether K positions fit; binary-search the largest feasible d. Verified against subset brute force on 100 random instances (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
