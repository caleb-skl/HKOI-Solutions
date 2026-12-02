# M1604 Valentine Sushi

Source: [HKOI Online Judge — M1604](https://judge.hkoi.org/task/M1604) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

N seats round a circular belt; seat i lists its favourite dishes (ΣD_i ≤ 10⁵). Q queries (L, R, X): is dish X liked by any seat on the clockwise arc from L to R (wrapping past N)? Answer Yes/No per query. N, M, Q ≤ 10⁵.

Samples: both reproduce (including the wrapping query 8 2 1 → Yes).

## Answer

[solution.cpp](solution.cpp). Keep each dish's fan seats as a sorted list (seats are read in order); each query is a binary search for a fan seat inside the arc — [L, R] directly, or [L, N] ∪ [1, R] when wrapped. Verified against arc enumeration on random cases.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
