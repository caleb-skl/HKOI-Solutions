# M0821 A sort of Shell

Source: [HKOI Online Judge — M0821](https://judge.hkoi.org/task/M0821) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

N shells stand in a line with given sizes. M helpers have lazy indices K (given in decreasing order); each helper, in turn, makes one pass over the pairs (i, i + K) and swaps an out-of-order pair. Print the total number of swaps.

Samples: N = 5, sizes 1 2 3 4 5, K = 3 1 → `0`. N = 10, sizes 10 7 5 3 8 2 9 1 4 6, K = 4 3 1 → `13`.

## Answer

[solution.cpp](solution.cpp). The statement's swap rule is loosely worded; the second sample pins it down exactly: each helper makes a single pass with i increasing, swapping whenever a[i] > a[i + K] (5 swaps at K = 4, then 3 at K = 3, then 5 at K = 1, totalling 13, and the array ends not fully sorted — a repeat-until-sorted reading gives a different count). Direct simulation is O(M·N), at most about 2 × 10⁶ steps within the limits (N < 100,000, M < 20). Verified against an independent simulation on 100 random instances (0 mismatches); both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
