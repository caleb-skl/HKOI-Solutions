# PL17A — Ambiguous Dates

Source: La Salle–Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL17A). Time limit 1.000 s, memory 256 MB. (The problem statement is © La Salle-Pui Ching Programming Challenge.) The group list gives this task the stale title "A. A+B (2006 P.C.)"; the page title is "Ambiguous Dates" and governs.

## Problem

A date (d, m) is ambiguous if swapping day and month gives a different valid date. A calendar has M months with lengths D[1..M] (M, D[i] ≤ 10^5, no leap years). Permute the lengths to minimise the number of ambiguous dates in a year, and output that minimum.

## Answer

`solution.cpp` (C++20). A pair (d, m), d ≠ m, is ambiguous iff d ≤ L[m] and m ≤ L[d] (lengths capped at M, since only d, m ≤ M matter). Sorting the lengths ascending by month index is optimal: swapping an inversion L[i] > L[j] (i < j) never turns a pair on — a pair (j, m) newly enabled by the swap has L[m] ≥ j > i, so (i, m) was already enabled, and the pair (i, j) itself can only turn off. With L ascending, for each m the valid partners d < m are exactly t_m ≤ d ≤ min(m − 1, L[m]), where t_m is the first index with L ≥ m; summing over m and doubling by symmetry gives the count. O(M log M).

## Verification

Both samples reproduced (Gregorian lengths → 132 in any order; [5, 1, 1] → 0 when sorted). Random small instances match a brute force over all permutations.
