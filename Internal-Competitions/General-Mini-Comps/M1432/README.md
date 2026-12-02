# M1432 Dr Jones and ACM

Source: [HKOI Online Judge — M1432](https://judge.hkoi.org/task/M1432) · Standard I/O.

## Problem

Count the sequences b_1 ≤ b_2 ≤ … ≤ b_k with all values in [1..n] such that b_i divides b_{i+1} for every i, modulo 1,000,000,007. (n, k ≤ 2000.)

## Answer

[solution.cpp](solution.cpp). Divisibility already implies the non-decreasing condition, so just count divisibility chains. DP over the last value: dp_{t+1}(v) = Σ_{d | v} dp_t(d), computed for all v in O(n log n) per step by iterating d and adding dp_t(d) to all multiples of d; k − 1 steps from dp_1 ≡ 1; the answer is Σ_v dp_k(v). Validated against direct enumeration for all n ≤ 7, k ≤ 5. Samples: → 5, 39, 2.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
