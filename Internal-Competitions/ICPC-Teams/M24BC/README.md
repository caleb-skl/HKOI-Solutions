# M24BC Conform to the Median

Source: [HKOI Online Judge — M24BC](https://judge.hkoi.org/task/M24BC) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Maintain an array A (N, Q ≤ 2×10⁵) under three operations: (1) given L < R, replace every A[L..R] by the median of A[L..R] — the element at position ⌊(len+1)/2⌋ in non-decreasing order, i.e. the lower median for even lengths; (2) given X, L, R, add X to every A[L..R]; (3) given an index, print its current value. Values start within ±10⁹ and can grow by up to Q·10⁹.

Sample: A = 1 2 3 4 5; conform [1,3] (→ 2 2 2 4 5), three reveals, add 4 to [2,4] (→ 2 6 6 8 5), three more reveals → outputs 2, 2, 2, 6, 8, 5.

## Answer

[solution.cpp](solution.cpp) uses an Old Driver Tree (Chtholly): a map of disjoint constant intervals. Range add splits at L and R+1 and bumps the stored value of each interval inside; a median assignment splits at the boundaries, collects the (value, length) pairs inside, sorts them to find the weighted lower median, then erases the range and inserts a single interval. Every interval destroyed by a collapse was created by an earlier split and each operation creates O(1) splits, so the total work is O((N + Q) log N) amortised. (The statement's description demands L < R for type 1 while its constraint list allows L = R; the code handles L = R as the trivial no-op it is.) Verified on the sample and against a naive simulation on 200 random small cases.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
