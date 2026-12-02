# NP2402 — 地圖探險 (explore)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2402). Time limit 1.000 s, memory 512 MB. File I/O: read from explore.in, write to explore.out. (The problem statement is © China Computer Federation.)

## Problem

A robot on an n × m grid ('.' empty, 'x' obstacle) starts at (x0, y0) facing d0 (0 east, 1 south, 2 west, 3 north). It performs k operations: if the cell directly ahead is inside the grid and empty, it moves there; otherwise it turns right in place, d ← (d+1) mod 4. Count the distinct cells ever visited, including the start. T ≤ 5 test cases; n, m ≤ 10³; k ≤ 10⁶.

Sample (two cases): a 1×5 corridor "....x", start (1,1) facing west, k=4 → 3; a 5×5 maze, start (1,1) facing east, k=20 → 13.

## Answer

`solution.cpp` (C++17). Direct simulation, O(1) per step with a visited bitmap: at most 5×10⁶ steps overall, far inside the limit — no cycle detection needed.

## Verification

Sample reproduces both outputs (3, 13); the printed walk for case 2 was also followed step by step in research. 120 random small grids against an independent Python simulation: 0 mismatches.
