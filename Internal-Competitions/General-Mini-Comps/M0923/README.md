# M0923 Online Maximum Contiguous Subsequence Sum

Source: [HKOI Online Judge — M0923](https://judge.hkoi.org/task/M0923) · Standard I/O · Time limit 1.000 s · Memory limit 32 MB.

## Problem

Given A_1..A_N, the maximum contiguous subsequence sum is the maximum of A_i + … + A_j over 1 ≤ i ≤ j ≤ N (non-empty subarrays only, so an all-negative array answers its largest element). Then Q point updates arrive (x_i k_i: set A_{x_i} = k_i). Print Q + 1 lines: the MCSS before any update and after each update. (1 ≤ N ≤ 100,000; 1 ≤ Q ≤ 10,000.)

Sample: A = 1 2 3 4 5 with updates (3, 6), (3, −10), (2, 2) → `15`, `18`, `9`, `9`.

## Answer

[solution.cpp](solution.cpp). A segment tree whose nodes keep (total sum, best prefix sum, best suffix sum, best subarray sum), merged in the standard way; each update is O(log N) and the root's best field is the answer. Sums need 64-bit (N × 32-bit values). Verified against Kadane recomputation after every update on 50 random instances (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
