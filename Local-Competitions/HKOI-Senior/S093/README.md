# S093 — Posters

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S093). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Posters are placed in order on a board of height H and infinite width, each at the integer position minimising x then y such that: interiors do not overlap and the poster is inside the board (rule 1), and for every earlier poster, the new poster's left edge is at or right of its right edge, or its top edge is at or below its bottom edge (rule 2).

## Answer

`solution.cpp` (C++20). Rule 2 already implies rule 1's non-overlap. For poster i with L = H − H_i, a left edge x is feasible iff max{bottom_j : right_j > x} ≤ L, and the minimal feasible x is max{right_j : bottom_j > L} (0 if none): any smaller x inherits a bottom above L, and at that x all posters with right edge beyond it have bottom ≤ L. Then y is that maximum bottom. One pass over the earlier posters per poster, O(N²) total.

## Verification

The sample placement is reproduced exactly. 150 random small boards match a brute-force search over all positions checking both rules directly.
