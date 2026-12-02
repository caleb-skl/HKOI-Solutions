# S152 — Apple Garden

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S152). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

An N × N garden (N ≤ 1000) has K ≤ 10^5 trees at distinct cells, one apple each. Find the maximum number of apples inside an M × M block of cells.

## Answer

`solution.cpp` (C++20) builds a 2-D prefix sum over the grid and evaluates every M × M block in O(1).

## Verification

Judge sample reproduced (2). The statement does not explicitly pin the square's placement; the standard reading (an M × M block of cells inside the garden) is used, consistent with the sample.
