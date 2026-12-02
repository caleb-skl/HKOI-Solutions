# PL23A — Always Right

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL23A). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

An `N × M` maze (`4 ≤ N, M ≤ 800`) of walls (`#`), empty cells (`.`), one start `S` and one end `E`; the outermost layer is all walls. Alice starts on `S` facing a given direction (`U`, `D`, `L` or `R`, given on the last input line). She can never turn left and can never turn in place: each move steps one cell forward — the cell in front must not be a wall — and a move may optionally also turn her 90° to the right after the step. Find the minimum number of moves to reach `E`, or output `−1` if it cannot be reached.

### Samples

Input:

```
6 7
#######
#.....#
#..##.#
#.S...#
#E....#
#######
U
```

Output: `12`.

Input:

```
5 4
####
#E.#
#S.#
#..#
####
R
```

Output: `5`.

## Answer

`solution.cpp` (C++17). Breadth-first search on the state space `(cell, facing direction)`: from each state, the forward cell (if not a wall) gives two successor states — same direction, or turned right — each costing one move. The answer is the distance of the first state whose cell is `E`.

## Verification

Both samples reproduce (12; 5). Checked against an independently written Python BFS on 200 random small mazes — 0 mismatches. A maximum-size open maze (`800 × 800`) runs in about 0.09 s on the archive machine.
