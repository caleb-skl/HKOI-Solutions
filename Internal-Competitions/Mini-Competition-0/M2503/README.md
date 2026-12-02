# M2503 Valentine's Preparation

Source: [HKOI Online Judge — M2503](https://judge.hkoi.org/task/M2503) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

N jackets (N ≤ 5×10⁴) have base score B_j and width W_j. For each of Q scenarios (Q ≤ 10⁵) with parameters D_i, C_i, output the best score max_j ( B_j − |D_i − (C_i + W_j)| ).

Sample: jackets (10, 5), (11, 7); scenarios (15, 10), (18, 10) → `10`, `10`.

## Answer

[solution.cpp](solution.cpp). With t = D − C the query is the upper envelope of tent functions B_j − |t − W_j|. Split at t: jackets with W_j ≤ t contribute (B_j + W_j) − t, the rest (B_j − W_j) + t. Sort by W, precompute prefix maxima of B + W and suffix maxima of B − W; each query is one binary search. Verified against brute force on random cases; the sample reproduces. (The page rotated only in its subtask table; the problem and sample were identical in both variants.)

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
