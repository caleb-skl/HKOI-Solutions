# M1714 Different Subarrays

Source: [HKOI Online Judge — M1714](https://judge.hkoi.org/task/M1714) · Standard I/O, 1.0 s, 256 MB.

## Problem

Given an array A_1..A_N and K queries (L_i, R_i), answer for each query the number of subarrays within [L_i, R_i] containing at least M distinct values. Constraints: 1 ≤ M ≤ N ≤ 10^5, 1 ≤ A_i ≤ 10^9, 1 ≤ K ≤ 10^5. (The page also defines partial credit — 50% of a subtask for getting the zero/non-zero pattern of all answers right; Sample 3 on the page illustrates that rule and is deliberately not a correct output. The solution here is exact.)

## Samples

```
10 2 / 2 1 2 1 1 3 1 2 1 3 / queries (2,5) (1,10) -> 5, 44
10 2 / 1 1 1 1 1 2 2 2 2 2 / queries (1,4) (4,7) (7,9) (5,6) (3,6) -> 0, 4, 0, 1, 3
```

## Answer

[solution.cpp](solution.cpp) — For each right end r, let g(r) be the largest l such that A[l..r] contains at least M distinct values (0 if none). g is non-decreasing and is computed with two pointers in O(N) after coordinate compression. A query (L, R) asks Σ_{r=L}^{R} max(0, g(r) − L + 1): for each right end, the valid left ends are L..g(r). Answer queries offline with L decreasing: stepping L down by 1 adds +1 to the contribution of every r ≥ max(L, r0), where r0 is the first index with g(r) ≥ L — a suffix because g is monotone, with r0 maintained by a pointer. A Fenwick tree supporting range add / range sum gives each query in O(log N). Verified against both samples and brute force on 200 random small cases.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
