# S172 — Degradion

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S172). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given two ascending arrays A and B of length N, one spell cast picks a course whose score is currently maximal and reduces it by any positive integer. Find a sequence of at most 5×10^6 casts after which the multiset of scores equals B, or output `Impossible`. Scoring: 100% requires a minimal-length, lexicographically largest sequence; 50% any minimal-length sequence; 25% any correct sequence.

## Answer

`solution.cpp` (C++20) always produces the 100% form. Let bmax = max(B). The course that ends at bmax has value ≥ bmax at all times, so **any course with A_i < bmax can never be a current maximum and can never be cast** — such courses are frozen and must occur in B with at least the same multiplicity. Together with sorted dominance (B_i ≤ A_i for all i) this condition is also sufficient: freeze the low courses, match equal values among the rest (only the value bmax can be shared, since the remaining A values are ≥ bmax and the remaining B values ≤ bmax), and cast each leftover course straight to its target in decreasing-start order — every changing course has start ≥ bmax ≥ every target, so it is a current maximum when its turn comes. Each changing course needs exactly one cast, hence minimality. For the lexicographically largest sequence, casts must be ordered by decreasing start value; the assignment among leftover courses is free, so the earliest (largest-start) group receives the smallest targets, and within a group the reductions are listed in decreasing order.

## Verification

All 4 judge samples reproduced, including Sample 3's lexicographically largest sequence [3, 1]. 120 random tiny instances (N ≤ 3, values ≤ 5) match BFS over all multisets on feasibility, minimal length and lexicographic maximality.
