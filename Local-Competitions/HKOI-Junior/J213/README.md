# J213 Paint the Wall

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J213). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On an R × C grid (R, C ≤ 100), paint exactly N cells black (the rest white) so as to maximise the number of pairs of edge-neighbouring cells with different colours. Output any optimal painting.

## Answer

The grid graph is bipartite under chessboard colouring, and an optimal black set is part-aligned. If N fits within one part, take that part's N highest-degree cells: no two are adjacent, so every edge incident to a black cell is a differing pair, contributing the sum of their degrees. If N exceeds a part's size, take the whole part plus the lowest-degree cells of the other part: every edge then differs except those incident to the extra cells, giving (total edges − sum of the extra degrees). The construction evaluates both orientations and outputs the better one.

Validation: all four samples' stated pair counts are matched, and the construction's output was checked against brute-force optima on every grid up to 3×4 and on 4×4, for every N — all agree. Nothing was submitted to the judge; solutions are written and tested locally only.
