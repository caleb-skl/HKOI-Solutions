# S124 — Gene Mutation

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S124). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A gene is a cycle of the numbers 1..N in clockwise order. One bond may be broken (once), the resulting chain reordered by adjacent swaps, and the bond re-formed. Find the minimum number of swaps that turns the cycle into 1, 2, …, N clockwise (any rotation).

## Answer

`solution.cpp` (C++20). For cut s and target rotation t the cost is the Kendall distance cost(s, t) between the linearisation A_s and the rotation T_t. With p(t) the position of value t in the input, cost(s, t+1) = cost(s, t) + N−1−2·((p(t)−s) mod N). Maintaining D_s = cost(s, t) − 2st removes the s-term: D changes by range-constant additions as t advances, and min_s cost(s, t) = min_s (D_s + 2st). A sqrt decomposition with per-block line hulls (slopes 2s, monotone queries) tracks the minimum over all (s, t) in O(N√N). The initial D is the inversion count of every rotation of the input.

## Verification

Both samples give 2. 150 random permutations (N ≤ 12) match a direct minimisation over all (cut, rotation) pairs; 40 random permutations (N ≤ 7) match a BFS over the adjacent-swap graph from every possible cut.
