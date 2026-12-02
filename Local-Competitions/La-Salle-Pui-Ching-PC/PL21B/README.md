# PL21B — Boat Assignment

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL21B). Time limit 1.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

N ≤ 20 animals have weights A_i; M ≤ 50 boats have capacities X_i. A boat may carry any set of animals whose total weight does not exceed its capacity. Find the minimum number of boats needed to carry all animals, or −1 if impossible.

## Answer

`solution.cpp` (C++17). Sort the capacities descending and fill the boats in that order (some optimal packing uses a prefix of the sorted boats: a used boat can always be swapped for an unused larger one). DP over subsets: dp[mask] = (boats started, remaining capacity of the current boat), lexicographically minimal — fewer boats first, then more room left — over all ways to place exactly the animals of mask. Adding an animal either fits the current boat or starts the next one. If some animal exceeds the largest capacity the answer is −1 at once. Complexity O(2^N · N).

## Verification

Both samples reproduce (2 and −1). 300 random instances (N ≤ 8, M ≤ 5) against a brute-force assignment search: 0 mismatches. (Note for future validators: the classic "try only the first empty bin" symmetry break is **invalid** when boat capacities differ — empty boats are not interchangeable. The brute force used here tries the first empty boat of each distinct capacity.)
