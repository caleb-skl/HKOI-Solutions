# NP2221 — 種花 (plant)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2221). Time limit 1.000 s, memory 512 MB. File I/O: read from plant.in, write to plant.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

An n×m garden (n, m ≤ 1000) has pit cells (1) where nothing can be planted. A C-shaped scheme plants exactly: a top arm (row x1, columns y0..y1), a bottom arm (row x2, columns y0..y2) and the spine (column y0, rows x1..x2), with x2 ≥ x1 + 2. An F-shaped scheme plants a top arm (row x1, to y1), a middle arm (row x2, to y2) and the spine (column y0, rows x1..x3), with x2 ≥ x1 + 2 and x3 ≥ x2 + 1. All planted cells must be non-pit, and both arms must extend strictly to the right of the spine (y1, y2 > y0 — the statement's "y0 < y1, y2 ≤ m" is ambiguous about y2, but the sample forces y2 > y0: otherwise the sample's V_C would be 6, not 4). For each of T ≤ 5 test cases, output (c·V_C) mod 998244353 and (f·V_F) mod 998244353, where c, f ∈ {0, 1} are given switches.

## Answer

`solution.cpp` (C++17). For a fixed spine column y0 and row x, let A[x][y0] be the number of arm choices in row x starting at y0 (the non-pit cells strictly right of y0 up to the first pit). Inside one vertical non-pit segment of column y0 spanning rows l..r, the C-shapes are Σ over x2 of A[x2]·(Σ of A[x1] for l ≤ x1 ≤ x2−2), and the F-shapes are the same sum with each x2 term multiplied by (r − x2), the number of choices for x3 below x2. Both are a single pass per segment with a lag-2 prefix sum, so each test case is O(nm).

## Verification

Sample reproduces (4 2). 300 random small grids against a brute-force enumeration of all shapes directly from the definition: 0 mismatches.
