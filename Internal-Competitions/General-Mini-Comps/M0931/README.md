# M0931 Cash Machine

Source: [HKOI Online Judge — M0931](https://judge.hkoi.org/task/M0931) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB. (Problem from ACM ICPC South East Europe 2002, per the page.)

## Problem

A cash machine holds N bill types; type k has denomination D_k and n_k bills in stock. Print the largest total amount ≤ cash that can be formed from the bills in stock. Input order traps: the first line is `cash N` (cash first), and each bill line is `n_k D_k` (count first, then denomination). (0 ≤ cash ≤ 200,000; 0 ≤ N ≤ 10; 0 ≤ n_k ≤ 5,000; 1 ≤ D_k ≤ 1,000.)

Samples: cash 735 with (4 × 125, 6 × 5, 3 × 350) → `735` (e.g. 350 + 3×125 + 2×5); cash 735 with N = 0 → `0`.

## Answer

[solution.cpp](solution.cpp). Bounded knapsack by binary splitting: each type becomes O(log n_k) 0/1 items, and a boolean DP over amounts up to cash tracks reachability; the answer is the largest reachable amount. Verified against a reachable-set enumeration on 100 random instances (0 mismatches); both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
