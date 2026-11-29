# M2534 Inversion Minimization

Source: [HKOI Online Judge — M2534](https://judge.hkoi.org/task/M2534) · Time limit: 1.000 s · Memory limit: 512 MB · C++20 only (function task)

## Problem

Given an array A of length N with entries in 1…K, except that some entries are −1 (unknown), replace each −1 by an integer from 1 to K so as to minimise the number of inversions (pairs i < j with A_i > A_j). Implement

```cpp
int64 minimum_inversions(int N, int K, int[] A)
```

called exactly once per test case, returning that minimum. The sample grader reads N K and the array, and prints the returned value.

## Samples

Input:
```
4 8
7 3 8 5
```
Output:
```
3
```

Input:
```
9 3
3 2 3 -1 -1 1 2 -1 1
```
Output:
```
17
```
(e.g. fill 1, 3, 3.)

Input:
```
7 8
8 -1 4 1 2 2 -1
```
Output:
```
8
```
(fill 1 and 8.)

## Constraints

1 ≤ N ≤ 10^6; 1 ≤ K ≤ 10^9. Subtasks: (1) 11 pts, N ≤ 100, K ≤ 100; (2) 16 pts, N ≤ 1000, K ≤ 1000; (3) 25 pts, N ≤ 10^5, K ≤ 10^5; (4) 18 pts, K ≤ 100; (5) 30 pts, no additional constraints.

## Answer

[solution.cpp](solution.cpp) — Inversions split into fixed known–known pairs (counted with a Fenwick tree), unknown–known costs f_i(v) = #{known before i greater than v} + #{known after i smaller than v}, and unknown–unknown pairs. Rounding any filled value down to the largest known value not exceeding it (or 1) never increases any f_i and never creates an inversion, so an optimum exists over the candidate set of distinct known values plus 1. A DP over the unknowns in position order, taking for each candidate value the better of the prefix minimum (previous value ≤ v, no new inversion) and the suffix minimum + 1 (previous value > v), is exact; it runs in O(#unknowns × #candidates), so it covers the small and medium subtasks and serves as a reference implementation for the largest ones. A `#ifdef LOCAL_TEST` main reproduces the sample grader. Verified on all three samples and against brute-force enumeration on random small cases.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
