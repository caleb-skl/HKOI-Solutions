# NP2424 — 樹上查詢 (query)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2424). Time limit 1.000 s, memory 1024 MB. File I/O: read from query.in, write to query.out. (The problem statement is © China Computer Federation.)

## Problem

A tree on n ≤ 5·10⁵ vertices is rooted at 1; dep(u) is the number of vertices on the path from 1 to u. For an interval [l, r] of vertex *labels*, LCA*(l, r) is the lowest common ancestor of all vertices l, l+1, …, r. Each of q ≤ 5·10⁵ queries (l, r, k) asks for the maximum of dep(LCA*(l′, r′)) over all subintervals [l′, r′] ⊆ [l, r] of length at least k.

Sample: edges 5-6, 6-1, 6-2, 2-3, 2-4; queries (2,5,2), (1,4,1), (1,6,3) → 3, 4, 3.

## Answer

`solution.cpp` (C++17).

Lemma: dep(LCA*(l, r)) = min_{i ∈ [l, r−1]} dep(LCA(i, i+1)) for r > l. (The LCA of a set is the LCA of its DFS-order extremes, so the depth is the minimum over all pairs; the minimum over pairs is attained at a label-consecutive pair — walking labels from x toward y, the first label entering y's child subtree of LCA(x, y) forms a consecutive pair whose LCA is no deeper.)

Set w_i = dep(LCA(i, i+1)). For k = 1 the answer is the maximum dep on [l, r] (sparse table). For k ≥ 2 the query becomes: the maximum, over subarrays of w[l..r−1] of length ≥ k−1, of the subarray minimum. This is answered for all queries by parallel binary search on the value: a threshold d is feasible iff the longest run of entries ≥ d inside [l, r−1] has length ≥ k−1; feasibility is monotone in d. Each round sweeps positions in decreasing w, maintaining the run structure with an ordered interval set plus a segment tree over run starts (for the maximum clipped run length). LCA is binary lifting after an iterative DFS. Complexity O((n + q) log n log n).

## Verification

Sample reproduces (3, 4, 3). 100 random small instances (n ≤ 9, mixed queries including k = 1) against brute force (folding LCA over each label interval and enumerating all subarrays): 0 mismatches.
