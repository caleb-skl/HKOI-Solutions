# M1222 Longest Increasing Subsequence

Source: [HKOI Online Judge — M1222](https://judge.hkoi.org/task/M1222) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Given an array of N integers (1 ≤ N ≤ 100,000, 1 ≤ a_i ≤ 10^9), output the length of its longest strictly increasing subsequence.

Sample: `5` / `3 5 5 1 6` → `3` (e.g. 3, 5, 6).

## Answer

[solution.cpp](solution.cpp). The patience method: tails[l] holds the smallest possible last element of an increasing subsequence of length l + 1; each x replaces the first tail ≥ x (lower_bound — using ≥, not >, is what makes the subsequence strictly increasing). The number of tails is the answer. O(N log N). Validated against the O(N²) DP on 200 random small arrays (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
