# M0712 Maximum Sum II

Source: [HKOI Online Judge — M0712](https://judge.hkoi.org/task/M0712) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Given an N × N matrix of integers in [1, 32767], choose N numbers, one from each row and each column, maximising the sum; print the maximum sum. (1 ≤ N ≤ 16.)

Sample: the matrix 1 1 10 / 2 5 10 / 1 10 3 → `22` (10 + 2 + 10).

## Answer

[solution.cpp](solution.cpp). The maximum-weight assignment problem; with N ≤ 16 a DP over column subsets (dp[mask] = best sum for the first popcount(mask) rows using the columns in mask) runs in O(N² · 2^N) ≈ 1.7 × 10⁷ steps. Verified against brute-force permutations on 40 random matrices (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
