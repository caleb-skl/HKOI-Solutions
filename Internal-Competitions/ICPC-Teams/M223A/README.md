# M223A Assembling Coloured Blocks

Source: [HKOI Online Judge — M223A](https://judge.hkoi.org/task/M223A) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

There are N columns (1 ≤ N ≤ 10⁴); column i must contain exactly H_i blocks (0 ≤ H_i ≤ 10⁹) stacked from the ground. No two blocks sharing an edge may have the same colour, horizontally or vertically. Alice has exactly R red and B blue blocks with R + B = Σ H_i. Decide whether a valid construction exists, and if so output the bottom block colour of each column ('R', 'B', or 'X' for an empty column); otherwise output "Impossible".

Samples: H = (1, 0, 0, 3, 2), R = 4, B = 2 → "RXXRB"; H = (1, 0, 0, 2), R = 1, B = 2 → "BXXR"; H = (2, 1, 2, 1, 0, 2), R = B = 4 → "Impossible".

## Answer

[solution.cpp](solution.cpp). The block grid is bipartite, and within each maximal run of non-zero columns (a segment) the bottom row connects everything, so the proper 2-colouring of a segment is forced up to a single flip: bottoms alternate along the segment and each column alternates upwards, a column contributing ⌈H/2⌉ blocks of its bottom colour and ⌊H/2⌋ of the other. Flipping segment s changes the total red count by Δ_s = Σ ±(H_i mod 2) over its columns, so |Δ_s| ≤ segment length and choosing flips to reach exactly R reds is a subset-sum over [−N, N], solved by bitset DP with backtracking. Verified on all three samples and 300 random small instances against brute force over all segment-flip assignments (both the verdict and the implied red total of every produced string).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
