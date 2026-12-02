# M1413 Energy Level

Source: [HKOI Online Judge — M1413](https://judge.hkoi.org/task/M1413) · Standard I/O.

## Problem

A J compound consists of up to 26 particles labelled A, B, C, …; some pairs are joined by a d-bond (symmetric). Every particle needs an energy level different from all particles it is d-bonded to. For each compound in the input, output the minimum number of different energy levels needed — the chromatic number of the bond graph. Input is a sequence of compounds: a line with the particle count (0 ends the input), then one line per particle in the form `A:BHI` listing its d-bonded neighbours (possibly none, `A:`). The answer is guaranteed to be less than 10.

## Answer

[solution.cpp](solution.cpp). Exact chromatic number via DSATUR branch-and-bound: a degree-ordered greedy colouring gives an initial upper bound; the search always branches on the uncoloured vertex with the highest saturation (most distinct colours among its neighbours), tries its feasible colours, then optionally a new colour, pruning whenever the current colour count reaches the incumbent. Easily fast enough for 26 vertices.

Validated against a brute-force k-colourability check on 120 random graphs with n ≤ 11 (0 mismatches). Sample: → 1, 3, 4.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
