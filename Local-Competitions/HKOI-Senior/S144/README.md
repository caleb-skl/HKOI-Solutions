# S144 — Pharmaceutical Company

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S144). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Choose a non-negative integer shift time s to maximise the medicine produced. Synthesis workers (X of them, worker i needs Ta_i hours per package) work in a window of s hours with Px + Qx hours lost to preparation and tidying; capsuling workers (Y, Tb_j) work in a window of T − s hours with Py + Qy lost. Medicine = min(powder produced, capsuling capacity). Output the smallest optimal s and the maximum. (The window assignment is pinned by the page's own sample explanation: at s = 14, T = 20 there are "12 hours for drug synthesis" and 4 working capsuling hours.)

## Answer

`solution.cpp` (C++20). powder(s) = Σ floor(max(0, s − Px − Qx)/Ta_i) is nondecreasing and capac(s) = Σ floor(max(0, T − s − Py − Qy)/Tb_j) is nonincreasing, so powder − capac is monotone and the maximum of min(powder, capac) sits at the crossing, found by binary search. The smallest optimal s is then the first s with powder(s) ≥ answer (capac there is at least the answer by optimality).

## Verification

Both judge samples reproduced (14/10 and 3/2). 300 random small cases match a brute-force scan over all s.
