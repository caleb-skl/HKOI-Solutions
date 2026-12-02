# PL19E — Eat More

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL19E). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Count the ways to split the array A (N ≤ 10⁵, |A_i| ≤ 10⁹) into consecutive non-empty groups such that every group's sum has absolute value at most K (K ≤ 10¹⁴). Answer modulo 1,000,000,007.

Samples: N = 4, K = 1, A = 2 −1 −1 0 → 4; N = 6, K = 2, A = 2 −1 3 −2 0 1 → 19.

## Answer

`solution.cpp` (C++17). With prefix sums P and dp[0] = 1, dp[i] = Σ dp[j] over j < i with |P_i − P_j| ≤ K. The prefix sums are not monotone (A_i can be negative), so all P values are coordinate-compressed and a Fenwick tree holds dp values keyed by P_j; each dp[i] is a range sum over [P_i − K, P_i + K] found by binary search. O(N log N).

## Verification

Both samples reproduce. 120 random small instances against the O(N²) prefix-sum DP: 0 mismatches.
