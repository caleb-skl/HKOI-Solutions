# T022 Bomber Man

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T022). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

An n × m maze (n, m ≤ 20) of pathways (0) and walls (1); you carry b ≤ 2 bombs, each of which can destroy exactly one wall cell. Find a shortest path (fewest steps, 4-directional moves) from the upper-left corner (1, 1) to the lower-right corner (n, m), entering wall cells only by spending bombs, and output the step count K followed by the K + 1 coordinates of one shortest path. The two corners are never walls.

Sample: b = 1 on the 5 × 6 maze of the statement → K = 9.

## Answer

Breadth-first search over (row, column, bombs used) — at most 20 · 20 · 3 states — with parent pointers to reconstruct the path. The sample's printed path runs along the top row and down the last column; the program may return a different shortest path (it finds one down the first column, also 9 steps using the single bomb).

Validation: 80 random small mazes — the returned K matches an independent BFS optimum, and every returned path is legal (adjacent steps, starts and ends correctly, at most b wall cells). Nothing was submitted to the judge; solutions are written and tested locally only.
