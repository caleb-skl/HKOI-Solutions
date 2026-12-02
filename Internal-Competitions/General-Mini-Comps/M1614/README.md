# M1614 Stable Set

Source: [HKOI Online Judge — M1614](https://judge.hkoi.org/task/M1614) · Standard I/O.

## Problem

Given a set A of distinct integers from [0, 65535] (N ≤ 65536), decide whether A is stable: 0 and 65535 belong to A, and A is closed under bitwise AND and OR of any of its subsets. Output YES or NO.

## Answer

[solution.cpp](solution.cpp). Two SOS (sum-over-subsets) DP passes over the 16-bit cube: g[x] = bitwise OR of all members of A that are submasks of x — A is OR-closed iff every x with g[x] = x belongs to A; h[x] = bitwise AND of all members that are supermasks of x — A is AND-closed iff every x with h[x] = x belongs to A. (Closure under arbitrary subsets reduces to these fixpoint conditions.) O(16 · 2^16).

Validated against a fixpoint-closure computation on 150 random and constructed sets (random sublattices, element-deleted variants, arbitrary sets; 0 mismatches). Samples: {0, 65535} → YES; {0, 1233, 65535} → YES; {0, 1233} → NO; {0, 1, 2, 65535} → NO; {0, 1, 2, 3, 65535} → YES.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
