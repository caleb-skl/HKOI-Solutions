# J044 Amazing Robot

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J044). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A robot on a P × P maze starts at (1, 1) and must reach (P, P). Each command (N/S/E/W) moves it one square, unless the target square holds an obstacle or lies outside the maze, in which case it stays put. Output a shortest possible command sequence (the count K, then one command per line). Obstacles are pairwise non-adjacent, not even diagonally.

## Answer

A blocked command is a no-op, so a shortest sequence never contains one — it is exactly a shortest grid path avoiding obstacles, found by BFS with parent pointers. (The non-adjacency of obstacles also guarantees the target is always reachable: no 8-connected obstacle chain can seal off a region.)

Validation: the sample maze yields a 6-command sequence (Manhattan-optimal), and on 50 random mazes the printed sequences are simulated under the blocking rules and arrive at (P, P) with length equal to an independently computed BFS distance. Nothing was submitted to the judge; solutions are written and tested locally only.
