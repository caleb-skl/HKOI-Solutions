# T041 Amazing Robot II

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T041). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On an N × N maze (N ≤ 15; `1` wall, `0` empty, `B` start, `A` destination) a robot initially faces a given direction. Commands: `M` moves one step in the facing direction (invalid into a wall or outside), `T` turns right by 90°. The robot stops immediately upon reaching the destination. Output the minimal number of commands. Time limit 1 s, memory 64 MB.

Sample: the 3×3 maze of the statement, facing N → 4 (M, M, T, M).

## Answer

Breadth-first search over (row, column, direction) — at most 15·15·4 states. If the destination is unreachable the program prints −1 (the statement does not cover that case).

Validation: the sample reproduces, and 200 random mazes (N ≤ 8) match an independent reference BFS. Nothing was submitted to the judge; solutions are written and tested locally only.
