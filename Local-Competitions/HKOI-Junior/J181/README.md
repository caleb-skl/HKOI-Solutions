# J181 Wings and Nuggets

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J181). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A single program handles one of four modes selected by the first input line: (1) the minimum cost of buying at least X Wings, sold in packs of 2 and 4 at given prices; (2) the maximum number of Wings buyable with at most Y dollars; (3) the minimum cost of buying at least X Nuggets, sold in packs of 4, 6 and 9; (4) the maximum number of Nuggets buyable with at most Y dollars. Bounds are small (X ≤ 100, Y ≤ 10000, prices ≤ 100).

## Answer

Modes 1 and 3 run an unbounded-knapsack DP for the exact minimum cost of each item count up to X plus the largest pack, then take the minimum over counts ≥ X. Modes 2 and 4 run a DP for the maximum item count at each exact cost up to Y.

Validation: all four samples reproduce, and 120 random small cases across all modes agree with exhaustive enumeration of pack combinations. Nothing was submitted to the judge; solutions are written and tested locally only.
