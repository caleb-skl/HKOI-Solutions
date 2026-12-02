# G275 — Riddler

Source: HKGOI, Local Competitions (https://judge.hkoi.org/task/G275). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On a 2×N grid, C clues sit in distinct cells. Output a Hamiltonian path (step numbers 1..2N for every cell) that starts at clue 1's cell and visits the clues in ascending order (not at fixed steps). A valid path is guaranteed to exist.

## Answer

`solution.cpp` (C++20). By the first step from clue 1's cell (r, c), any solution has a forced shape: stepping into one side block makes that block a detour — entered at (r, c−1) and left at (other, c−1) — and cut parity (every interior cut is crossed exactly twice, once per row) makes that detour the unique snake. The path then steps to (other, c) and finishes with a contiguous tail traversal of the remaining strip; a vertical first step strands a side block unless that side is empty. So the solver tries both patterns (detour left / detour right, either possibly empty), checks the detour's clues against the running clue order, and finds the tail by an iterative DFS over the strip with clue-order, degree and fully-visited-column barrier pruning. The tail family is richer than the two plain snakes — e.g. the zipper that crosses at every column (needed already at N = 3) — which is why the tail is searched rather than enumerated.

## Verification

Samples 1 and 3 reproduce the printed paths exactly (sample 1's input also admits the printed sample-2 path). 320 random solvable boards with N ≤ 5 (solvability decided by exhaustive DFS) all produce paths passing an independent checker; two N = 200000 instances with 5000 clues placed along a zipper and along an interior-start snake solve in under 0.2 s.
