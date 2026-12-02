# NP2204 — 上升點列 (point)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2204). Time limit 1.000 s, memory 512 MB. File I/O: read from point.in, write to point.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

Given n ≤ 500 distinct integer points (coordinates up to 10⁹), you may add up to k ≤ 100 further integer points anywhere. From the n + k points, form the longest possible sequence whose consecutive points are at Euclidean distance exactly 1 with both coordinates non-decreasing — each step is (1, 0) or (0, 1).

Samples: 8 points with k = 2 → 8; 4 points with k = 100 → 103.

## Answer

`solution.cpp` (C++17). A chain through given points p₁, …, p_t in coordinatewise non-decreasing order needs Σ (manhattan(p_i, p_{i+1}) − 1) added points strictly between consecutive given points (any monotone lattice path between them has the same number of interior points, and the rectangles of consecutive segments meet only at shared endpoints, so no added point is double-counted or wasted). Leftover budget extends the chain at either end, so the answer is max{ t + k : some t-chain has internal cost ≤ k }. DP over points sorted by (x, y): dp[i][t] = minimum internal added cost of a t-point chain ending at point i. O(n³) = 1.25×10⁸ worst case.

## Verification

Both samples reproduce. 60 random small instances (points on a 6×6 grid, k ≤ 4) against an independent grid DP over cells with an added-point budget dimension: 0 mismatches.
