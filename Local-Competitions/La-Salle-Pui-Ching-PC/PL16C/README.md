# PL16C — Annoying Mathematics

Source: La Salle–Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL16C). Time limit 2.000 s, memory 64 MB. (The problem statement is © La Salle-Pui Ching Programming Challenge.) The group list title "Counting Squares (2006 P.C.)" is stale; the page title is "Annoying Mathematics" and governs.

## Problem

There are R cards numbered 1..R. Output N distinct integers in [1, R] whose least common multiple is exactly K, or -1 if impossible (1 ≤ N ≤ 10^5; 1 ≤ R, K ≤ 10^9).

## Answer

`solution.cpp` (C++20). Every chosen integer must divide K. For each prime power q = p^e exactly dividing K, some chosen integer must be a multiple of q, so q ≤ R is necessary. One integer can cover several prime powers at once; covering all of them with the fewest divisors of K bounded by R is a bin packing of the prime powers (K ≤ 10^9 has at most 9 distinct prime factors), solved exactly by subset DP over the prime powers (a subset can share one integer iff its product is ≤ R). The cover is then padded with arbitrary unused divisors of K not exceeding R; feasibility is exactly: minimum cover size ≤ N ≤ (number of divisors of K that are ≤ R).

## Verification

All three samples produce valid sets (checked by recomputing the LCM), and the page's worked example (N=3, R=8, K=12) is consistent. Random small instances (R ≤ 12) agree with exhaustive search: every output set is distinct, in range, and has LCM exactly K, and -1 is printed exactly when no such set exists.
