# PL19F — Find the Base

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL19F). Time limit 1.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Given N integers A_i ≤ 10⁵ and a favourite number M (N, M, B ≤ 10⁵), for every base x from 2 to B count how many A_i have base-x digit sum exactly M (digits are the numeric values 0…x−1). Output the number of bases attaining the maximum count, then those bases in ascending order.

Samples: N = 3, M = 3, B = 5, A = 1 3 12 → 1, then "4"; N = 8, M = 3, B = 15, A = 1 2 2 3 5 16 18 26 → 3, then "4 6 14".

## Answer

`solution.cpp` (C++17). Split at x = 316. For small bases, digit sums of all v ≤ max A come from ds(v) = ds(v / x) + v % x in increasing v — O(316 · 10⁵). For bases x ≥ 317 every v ≤ 10⁵ < x² has at most two digits, v = a·x + b, and digit sum a + b = M forces v = a·(x − 1) + M; enumerate the (a, t = x − 1) pairs with 1 ≤ a ≤ M, a ≤ t and M − a ≤ t (about 7×10⁵ pairs). Single-digit values in large bases have digit sum v itself, so v = M adds freq[M] to every base x > M by a range add.

## Verification

Both samples reproduce. 50 random instances with B up to 700 (exercising the large-base path) and A_i up to 10⁵ against a brute-force per-base digit-sum count: 0 mismatches.
