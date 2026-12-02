# S122 — Toothpicks

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S122). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N non-overlapping axis-aligned rectangles are filled with unit squares. Find the number of unit toothpicks needed to form the pattern — the number of distinct unit edges of the union of the squares (shared edges counted once, as the page's figure and samples show; rectangles may touch).

## Answer

`solution.cpp` (C++20). A w × h rectangle contributes 2wh + w + h edges (interior grid lines plus boundary). A boundary segment shared by two rectangles is counted twice in that sum but is one interior edge of the union, so the total touching length over all O(N²) rectangle pairs is subtracted once.

## Verification

Both samples reproduced (13 and 202). 200 random small cases match a brute-force count over the explicit set of unit squares and edges.
