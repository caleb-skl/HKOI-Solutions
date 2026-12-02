# NP2001 — 優秀的拆分 (Excellent Decomposition)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2001). Time limit 1.000 s, memory 256 MB. File I/O: read from power.in, write to power.out. (The problem statement is © China Computer Federation.)

## Problem

Given n ≤ 10⁷, write n as a sum of distinct powers of 2 with positive exponents (2, 4, 8, …; 1 = 2⁰ is not allowed), in decreasing order, or output −1 if impossible.

## Answer

`solution.cpp` (C++17). A sum of distinct powers of 2, each at least 2, is even; conversely every even n has its binary expansion, which uses only distinct powers of 2, all with exponent ≥ 1 exactly when n is even. Odd n is impossible because any such sum is even. The split, when it exists, is the binary expansion, output from the largest power down.

## Verification

Both samples reproduce (6 → `4 2`; 7 → `−1`). Checked for all n ≤ 2000: odd n gives −1, and even n gives a decreasing list of distinct powers of 2 (each ≥ 2) summing to n.
