# M1731 Mock Quizzes

Source: [HKOI Online Judge — M1731](https://judge.hkoi.org/task/M1731) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Answer up to 10⁵ queries Σ_{r=0}^{k} C(n, r) mod 1,000,000,007, with 0 ≤ k ≤ n ≤ 10⁵.

Samples: (5,5) → 32, (6,3) → 42, (4,2) → 11, plus a 10-query sample with large n (all ten outputs verified computationally in the validator).

## Answer

[solution.cpp](solution.cpp). For fixed k, S(n, k) = 2·S(n−1, k) − C(n−1, k). Full prefix-sum rows are precomputed at anchor rows spaced B = 316 apart (O(N²/B) time and memory), factorials give O(1) binomials, and each query unrolls the recurrence at most B steps from its anchor, using S(n0, k) = 2^{n0} when k ≥ n0. Verified on both samples, 60 random queries against exact integer sums, and max-size spot checks at n = 100000.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
