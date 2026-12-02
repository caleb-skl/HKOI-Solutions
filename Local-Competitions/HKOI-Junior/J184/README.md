# J184 Mysterious Area

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J184). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Pillars stand at x = 3i (i = 1…N, N ≤ 2×10⁵) with heights H_1…H_N forming a permutation of 1…N. A bird starts at (1, N) flying right; whenever its next cell would be a pillar cell, it instead drops 1 unit and reverses direction. Determine whether it escapes on the left (and at what height) or drops into the sea (and at what x), and the total number of cells traversed — counting the start cell and each drop-down cell, but not the terminal x = 0 or y = 0 cell.

## Answer

Every bump lowers the bird's height by exactly 1, so there are at most N bumps and the flight is a sequence of horizontal legs between bumps. At height y the blocking pillars are exactly those with H ≥ y; keeping their x-coordinates in an ordered set — initially just the height-N pillar, inserting the pillar of height y each time the bird drops to y — lets each leg be resolved with one successor/predecessor query, accumulating leg lengths into the count. If a leftward leg finds no blocker, the bird escapes; if a bump takes y to 0, it drops at its current x. O(N log N) overall.

Validation: all three samples reproduce exactly (DROP 20 / 32, DROP 11 / 47, ESCAPE 6 / 28), and 300 random small permutations agree with a cell-by-cell simulation. Nothing was submitted to the judge; solutions are written and tested locally only.
