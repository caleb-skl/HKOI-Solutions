# M1613 Fair Patrol

Source: [HKOI Online Judge — M1613](https://judge.hkoi.org/task/M1613) · Standard I/O.

## Problem

Split a_1..a_N (3 ≤ N ≤ 10^5, a_i positive ≤ 10^9) into 3 nonempty contiguous segments so as to minimise (max − min) of the three segment sums.

## Answer

[solution.cpp](solution.cpp). With prefix sums P, fix the middle cut j (segments P[i], P[j] − P[i], S − P[j]). As i grows, the range of the three sums is piecewise linear in P[i] with kinks only where P[i] = P[j]/2, P[i] = S − P[j], or P[i] = P[j] − (S − P[j]); so for each j it suffices to check the prefix indices within ±2 of the binary-search positions of those three targets. O(N log N) overall.

Validated against enumeration of all cut pairs on 200 small random cases (0 mismatches). Samples: `10 20 30` → 20; `100 400 200 500 700 300 900 600` → 500.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
