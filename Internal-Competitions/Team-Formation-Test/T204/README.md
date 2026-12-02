# T204 Metros of Runeterra

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T204). Output-only task. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

For each of 10 regions, given N towns with coordinates and a demand matrix P, build at most M tracks (straight segments between towns). Towns i, j are connected if a path of tracks joins them; the satisfaction is S = Σ over connected pairs of P_ij / d_ij, where d_ij is the shortest-path length along tracks (Euclidean edge lengths). Each case scores min(10, 10·(S/T)³) for a given target T. The page rotates between two statement variants; the archived one (live-last, matching the downloadable input zip) has N = 7..80 and M = 7..100 across the cases; the other variant (N up to 3000) is not the one the inputs belong to.

## Answer

The filed `solution.cpp` is the optimiser used to produce the outputs: greedy addition of the edge with the best satisfaction gain (with incremental all-pairs shortest paths), followed by swap local search and jittered restarts; a separate simulated-annealing pass (exact Floyd re-evaluation, seeded from the greedy outputs) improved the large cases further. The outputs `metro1.txt`–`metro10.txt` are the best networks found; they are archived, not uploaded (this archive never submits to the judge).

Achieved satisfaction per case (independently re-verified with a Python Floyd–Warshall checker that reproduces the statement sample S = 100.154 exactly):

| Case | N | M | S | T | Score |
|---|---|---|---|---|---|
| 1 | 7 | 8 | 12000.070 | 12000 | 10.00 |
| 2 | 8 | 7 | 5000.012 | 5000 | 10.00 |
| 3 | 8 | 13 | 7500.008 | 7500 | 10.00 |
| 4 | 15 | 20 | 35000.035 | 35000 | 10.00 |
| 5 | 35 | 20 | 22500.041 | 22500 | 10.00 |
| 6 | 30 | 38 | 150000.344 | 150000 | 10.00 |
| 7 | 40 | 40 | 27996.390 | 28000 | 10.00 |
| 8 | 49 | 60 | 99800.683 | 100000 | 9.94 |
| 9 | 60 | 38 | 79797.927 | 80000 | 9.92 |
| 10 | 80 | 100 | 396157.566 | 400000 | 9.71 |

Cases 1 and 2 are proven optimal by exhaustive enumeration. Estimated total ≈ **99.6 / 100**. Nothing was submitted to the judge; solutions are written and tested locally only.
