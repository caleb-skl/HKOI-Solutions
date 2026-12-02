# NP2224 — 比賽 (match)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2224). Time limit 2.000 s, memory 256 MB. File I/O: read from match.in, write to match.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

Two teams have skill arrays a and b, each a permutation of 1..n (n, Q ≤ 2.5·10⁵). For each query [l, r], output the sum over all subarrays [p, q] ⊆ [l, r] of (max a on [p, q]) · (max b on [p, q]), modulo 2⁶⁴. (The input's first line is "T n" with T the test-point id, 0 for samples.)

## Answer

`solution.cpp` (C++17), all arithmetic in `uint64_t` (wrapping is exactly mod 2⁶⁴). Divide and conquer on the array: a subarray with p < q is counted at the unique node whose midpoint it crosses; single-element subarrays are included in precomputed segment totals.

At a node [L, R] with midpoint mid, the maxima LA[p] = max a on [p, mid], LB[p] (and RA, RB on the right) are step functions, so each side compresses into segments of constant (max a, max b) pairs. For the crossing queries of the node, sweep the left segments from mid leftwards while a lazy segment tree over the right side maintains acc[q] = Σ over swept segments of cnt · max(X, RA[q]) · max(Y, RB[q]). The product splits into at most three q-intervals with the forms const, Y·RA[q], X·RB[q], RA[q]·RB[q], so range-add / prefix-sum with four lazy channels suffices. A query is answered when the sweep reaches its l: the fully swept segments come from the segment tree, and its own partial segment is evaluated from static right-side prefix sums by splitting at the thresholds where the right maxima exceed X and Y.

A crossing query also spawns the two edge-aligned subqueries [l, mid] and [mid+1, r]; a subquery equal to a whole child segment is answered from Tot[node], the total over all subarrays of that segment, precomputed bottom-up for every node using the same segment machinery for the crossing part. Each query therefore costs O(log n) crossing computations.

## Verification

The sample reproduces (8). Validation against brute force: 40 random small arrays (n ≤ 11) with **all** queries, 12 medium arrays (n ≤ 120) with 60 random queries each, and adversarial permutations (sorted, reverse-sorted, valley, and mixes) — 0 mismatches. A random instance with n = Q = 20,000 runs in about 0.1 s.
