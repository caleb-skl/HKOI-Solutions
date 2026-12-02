# NP2323 — 雙序列拓展 (expand)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2323). Time limit 1.000 s, memory 512 MB. File I/O: read from expand.in, write to expand.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

A sequence B is an expansion of A if each a_i is repeated a positive number of times, in order. Given X (length n) and Y (length m), decide whether X and Y have expansions F, G to the common length l₀ = 10¹⁰⁰ such that all differences f_i − g_i have the same strict sign. Then answer q ≤ 60 further independent queries, each modifying some entries of the original X and Y (total modifications ≤ 5×10⁵). n, m ≤ 5×10⁵, values < 10⁹. Output the (q+1)-digit string of 0/1 answers.

Sample: X = 8 6 9, Y = 1 7 4 with three modification queries → 1001.

## Answer

`solution.cpp` (C++17). Expansions to a common length correspond exactly to monotone lattice paths from (1, 1) to (n, m) with steps (1, 0), (0, 1), (1, 1) through the aligned cell pairs, so one sign direction is feasible iff such a path uses only cells with x_i < y_j (the other direction is the same test with X and Y swapped). By planar duality, the path is blocked iff the bad cells (x_i ≥ y_j) contain a king chain (steps (−1, 0), (0, +1), (−1, +1)) from the far boundary (i = n or j = 1) to the near boundary (i = 1 or j = m).

The chain-reachable set is computed column by column. In each column it is a union of prefixes of the maximal runs of rows with x_i ≥ y_j; a run is activated when it meets the previous column's set, that set shifted by one row, or the permanent seed row n. Runs are located with a segment tree over X (previous/next position with value below the threshold), and a run of identical consecutive thresholds reuses a fixed point of the transition.

Note on complexity: each column costs time proportional to the number of active intervals, so adversarial inputs can be slow, although typical and structured inputs converge quickly (the fixed-point skip handles constant thresholds). The decision procedure itself is exact.

## Verification

Sample reproduces (1001, including all three modification queries). 120 random instances (n, m ≤ 6, with random modification queries) against a brute-force grid path DP: 0 mismatches. Extensive small-case analysis during development confirmed that no criterion based only on endpoint/min/max statistics or single prefix/suffix corner cuts is sufficient — the chain condition above is the exact obstruction (e.g. X = 0 2 1, Y = 3 1 2 is infeasible although all endpoint and extremal comparisons pass).
