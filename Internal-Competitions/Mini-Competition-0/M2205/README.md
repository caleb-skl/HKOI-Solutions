# M2205 Subsample

Source: [HKOI Online Judge — M2205](https://judge.hkoi.org/task/M2205) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Array A (N ≤ 5×10⁵) with point updates and subsequence queries: is the given sequence B a subsequence of the current A? Total pattern length ≤ 10⁶. Answer `Yes`/`No` per query.

Sample: (1,1,6) yes, (3,1,4,2) no, after A₁ := 9 the query (9,1,6) yes.

## Answer

[solution.cpp](solution.cpp). Greedy matching with one ordered set of positions per distinct value: each pattern element takes the earliest occurrence after the current position (upper_bound, O(log N)); updates move one position between two sets. Verified against a naive scan on random small cases.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
