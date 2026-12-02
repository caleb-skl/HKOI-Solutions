# PL23C — Cross Across the Grid

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL23C). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

An `N × N` grid (`N` odd, `N ≤ 100`) of uppercase letters is divided into concentric ring layers. Each layer may be rotated any number of times, in either direction; one rotation shifts the ring's contents by one cell and costs 1. Find the minimum total number of rotations after which every cell on the two diagonals (the X) shows the same character.

### Samples

Input:

```
5
TYEKL
RDEBP
EEEEE
XHEFY
YUEWD
```

Output: `3`. (Rotate layer 1 anticlockwise twice and layer 2 clockwise once, putting `E` on every diagonal cell.)

Input:

```
9
NMJIITCUS
LXRQWKIXL
UIIKXDIHV
UBTFITYDO
IXKIIILSI
ABCSIPMLJ
YYIFIFIIM
CKINGHZGY
JELGIUBYY
```

Output: `6`.

## Answer

`solution.cpp` (C++17). The centre cell lies on both diagonals and can never change, so the common character is forced to be the centre letter, and the layers are independent. List a ring's cells in cyclic order starting at a corner; the ring's four diagonal cells sit at indices `0, d, 2d, 3d`, where `d` is the side length minus one. After any rotation, the letters landing on the corners are exactly those at indices `ρ, ρ+d, ρ+2d, ρ+3d` for some residue `ρ ∈ [0, d)`, and every residue is attainable. A residue works iff all four of those cells already hold the centre letter, and its cheapest shift costs `min(ρ, d − ρ)`. The answer is the sum of the layer minima.

The statement names no output for the case where some layer has no working residue; the solution prints `−1` then. (If the test data guarantees a solution, that branch never triggers.)

## Verification

Both samples reproduce (3; 6). Checked against an exhaustive try-every-shift search on 300 random grids (including impossible ones) — 0 mismatches.
