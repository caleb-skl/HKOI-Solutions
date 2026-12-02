# M2602 Perfect Collage

Source: [HKOI Online Judge — M2602](https://judge.hkoi.org/task/M2602) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0 (2026).

## Problem

Given N photos (2 ≤ N ≤ 4, each Wᵢ × Hᵢ with Wᵢ, Hᵢ ≤ 20, no rotation), decide whether they tile some rectangle exactly, and if so output one: `YES`, the collage dimensions, and H rows of W digits (digit i = photo i). Otherwise output `NO`. Special judge — the samples give two different valid collages for the same input.

Samples include two 2×3 photos (tileable), a 2×2 with two 1×1s (tileable), a 4-photo case (tileable), and 2×2 + 2×2 + 3×3 → `NO` (area 17 is not composite enough to help — no factorisation fits).

## Answer

[solution.cpp](solution.cpp). The collage area must equal the total photo area; try every factor pair (W, H) and run exact-cover backtracking that places the next photo's top-left corner at the first empty cell. With N ≤ 4 the search is tiny. Verified by an independent tiling checker plus a brute-force existence search on 40 random instances; all samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
