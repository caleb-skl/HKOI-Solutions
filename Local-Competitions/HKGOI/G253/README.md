# G253 — Navigation

Source: HKGOI, Local Competitions (https://judge.hkoi.org/task/G253). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Bob starts at (X1, Y1) and must reach (X2, Y2) on an infinite grid. One move goes 1 unit or K units (K ≥ 2) in a cardinal direction. Output a shortest move string (lowercase letter = 1 unit, uppercase = K units; E/W/N/S); any shortest string is accepted. Coordinates up to 10^9 in absolute value. Input is five lines: X1, Y1, K, X2, Y2 (the page's prose says "the first two lines contain two integers X1 and Y1", but the samples and Figure 1 confirm one integer per line).

## Answer

`solution.cpp` (C++20). The axes are independent. For one axis with displacement m ≥ 0, write m = qK + r. Using t net long steps costs |t| + |m − tK|, which decreases up to t = q and increases from t = q + 1 on, so the optimum is min(q + r, q + 1 + (K − r)): go straight with q long steps and r singles, or overshoot with q + 1 long steps and K − r singles back. Emit the x moves, then the y moves.

## Verification

All four samples produce shortest strings ending at the target (Sample 1 yields "eess", one of the alternatives the page itself names). 200 random small cases match a BFS optimum for both endpoint and length.
