# S192 — Two Towers

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S192). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On an N × M grid, tower A at (xA, yA) with power PA and tower B at (xB, yB) with power PB give cell (i, j) the value max(PA − distA, PB − distB) with Manhattan distances. Output the minimum value over all cells. The constraint N·M ≤ 100,000 bounds the grid size (the stated power bound says ≥ 1, but Sample 1 uses PB = 0, so zero must be handled).

## Answer

`solution.cpp` (C++20) evaluates every cell directly in O(N·M) time and O(1) memory, using 64-bit arithmetic.

## Verification

All 5 judge samples reproduced (4, 8, 5, 6, 1), and 200 random instances match an independent Python implementation of the same formula.
