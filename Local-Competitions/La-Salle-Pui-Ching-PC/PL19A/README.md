# PL19A — A Billionaire

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL19A). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Alice starts with K dollars and earns exactly E dollars per day (on day t she holds K + tE minus what she has spent). She wants all N ≤ 200 luxury items priced c_i, buying at most one per day, never letting her wealth go negative; she may skip days to save up, and may buy in any order. Find the minimum number of days needed to own everything. K, E, c_i ≤ 10⁷.

Samples: (N, K, E) = (3, 2, 2), prices 4 5 3 → 5; (2, 10, 10), prices 5 5 → 2.

## Answer

`solution.cpp` (C++17). Buying in nondecreasing price order is optimal: if a dearer item is bought on day t and a cheaper one on day t′ > t, swapping them stays feasible — the cheaper item is affordable on day t, and by day t′ the total spent is unchanged, so the dearer item is affordable then too. With the order fixed, buy each item as early as possible: its day is max(previous day + 1, the first day with K + day·E ≥ price + already spent).

## Verification

Both samples reproduce. 60 random instances (N ≤ 7) against brute force over all purchase permutations with earliest-feasible scheduling: 0 mismatches.
