# M1122 Apple Garden

Source: [HKOI Online Judge — M1122](https://judge.hkoi.org/task/M1122) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

There are M apples numbered 1..M and N people in order. Person i wants apple A_i: if it is still free they take it; otherwise they take the nearest free apple with a larger number; if there is none, they take nothing. Output, for each person in order, the number of the apple taken, or −1 — one per line. (1 ≤ N, M ≤ 100,000; 1 ≤ A_i ≤ M.)

Sample: `5 4` with wants 3, 3, 4, 2, 2 → `3, 4, -1, 2, -1` (person 2 falls forward from the taken 3 to the free 4; person 3 finds nothing beyond 4).

## Answer

[solution.cpp](solution.cpp). A disjoint-set-union "next free" structure: find(x) returns the smallest free apple ≥ x (M+1 if none); taking apple x links it to find(x+1). Nearly O(1) per person. Validated against a naive simulation on 200 random instances (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
