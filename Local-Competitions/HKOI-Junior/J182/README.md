# J182 Rope

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J182). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On an R × C grid (R, C ≤ 300) with N black cells, cover every uncoloured cell exactly once with rope segments — vertex-disjoint paths through uncoloured cells. Using at most N + 1 segments scores full marks ("excellent"); an excellent arrangement is guaranteed to exist.

## Answer

Take the boustrophedon (snake) Hamiltonian path of the whole grid — row 1 left to right, row 2 right to left, and so on — and cut it at the black cells. Deleting N cells from a path leaves at most N + 1 maximal white segments, and each segment, taken in snake order, is a valid rope. So the construction always achieves the excellent bound M ≤ N + 1.

Validation: the samples' grids produce excellent arrangements, and 60 random grids were checked mechanically — every uncoloured cell covered exactly once, consecutive cells in each rope edge-adjacent, and M ≤ N + 1 throughout. Nothing was submitted to the judge; solutions are written and tested locally only.
