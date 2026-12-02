# S191 — Unstoppable Onslaught

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S191). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On an R × C grid (R, C ≤ 2000) with N existing obstacles, Sion moves only up/right from (1,1) to the nexus (R,C). Place the minimum number of additional obstacles (never on (1,1) or (R,C)) so the nexus becomes unreachable, and output the placements.

## Answer

`solution.cpp` (C++20). The answer is always 0, 1 or 2: blocking both first-step cells (1,2) and (2,1) always works. A single cell v blocks everything iff it is the **unique** usable cell on its diagonal x + y = const, where usable means reachable from (1,1) and able to reach (R,C) — every monotone path crosses each diagonal exactly once, so a unique usable cell is forced on every path, and any second usable cell on the diagonal yields a path avoiding v. Compute reachability from the start and to the target by two DP sweeps; if the target is already unreachable answer 0, else if some interior diagonal has exactly one usable cell answer 1 with that cell, else answer 2 with (1,2) and (2,1). O(R·C) time and memory.

## Verification

All 3 judge samples reproduced (sample 2's answer (1,2) is one of the placements the statement lists as valid). 400 random small grids match a brute-force search over all placement subsets of size ≤ 2, and every emitted placement was verified to actually disconnect the target without using forbidden cells.
