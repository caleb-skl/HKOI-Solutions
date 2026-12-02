# M2101 Social Distancing and Exam

Source: [HKOI Online Judge — M2101](https://judge.hkoi.org/task/M2101) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Partition the N×M grid (N·M ≤ 5×10⁵) into exactly K areas of the same shape (rotations/reflections allowed), outputting a letter grid where different areas that touch edge-wise get different letters (letters may repeat for separated areas), or print `Impossible`.

Samples: 6×8 with K = 10 → Impossible; 6×6 with K = 4 → tilings by 3×3 squares (and by 9-cell spirals) are accepted.

## Answer

[solution.cpp](solution.cpp). Congruent areas have equal area, so K | N·M is necessary. It is also sufficient using rectangles: with tile size s = NM/K, let g = gcd(s, M) and h = s/g; then g | M trivially and h | N because gcd(h, M/g) = 1, so h×g blocks tile the grid, exactly K of them. Block (br, bc) is labelled (br mod 2)·13 + (bc mod 13), which separates all edge-neighbours (and even diagonal neighbours). Verified by a component checker over all (N, M, K) with N, M ≤ 6.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
