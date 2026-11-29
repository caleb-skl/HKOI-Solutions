# M2412 Piston

Source: [HKOI Online Judge — M2412](https://judge.hkoi.org/task/M2412) · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A factory has 12550821 rows and columns, but pistons are initially placed only in the first N rows, described by the westernmost 10 cells of each row: `v` is a Permanent Piston (faces south; once activated its head extends one cell south and never retracts; it can be activated only once), `>` is a Temporary Piston (faces east; its head extends one cell east and retracts 0.5 seconds later; it can be activated repeatedly), `.` is empty.

Strong glue: a Permanent Piston is glued on the north side of its base and the south side of its head; a Temporary Piston on the north and south sides of its base (its head has none). Two pistons whose glued sides touch stay connected. When a piston is activated and its head's cell is occupied, it pushes that piston — together with all pistons connected to it, and transitively whatever those run into — one cell in the facing direction.

T actions follow, one per second: type 1 activates the piston whose base is currently at (X, Y) (the location and type are guaranteed correct); type 2 asks whether cell (U, V) is currently empty (occupied = by a base or a head). Answer each type-2 query with `Yes` (empty) or `No`.

## Input

First line: N. Then N strings of length 10. Then T, then T action lines: `1 X Y P` (P is `v` or `>`) or `2 U V`.

## Output

One line per type-2 query: `Yes` or `No`.

## Samples

Input:
```
7
v.........
v.........
..........
v.........
>.v.......
.>........
.v........
8
1 2 1 v
1 1 1 v
1 5 3 v
1 6 1 >
2 6 4
2 6 2
1 5 1 v
2 7 1
```
Output:
```
No
Yes
No
```
(The second activation pushes the piston at (2, 1) and, through it, the ones at (4, 1) and (5, 1) one cell south — which is why the fourth action can address the temporary piston at (6, 1) and the seventh the permanent one at (5, 1). The temporary head at (6, 2) has retracted before the second query, but the permanent head it pushed to (6, 4) stays.)

Input:
```
2
>.........
.>........
2
1 1 1 >
2 2 1
```
Output:
```
Yes
```

## Constraints

1 ≤ N ≤ 10^5; 1 ≤ T ≤ 10^6; activations and queries satisfy 1 ≤ X, U ≤ N and 1 ≤ Y, V ≤ 10. Subtasks: (1) 16 pts: N ≤ 1000, all pistons initially in column 1; (2) 24 pts: all pistons initially in column 1; (3) 17 pts: only Temporary Pistons; (4) 29 pts: pistons initially in columns 1–2, at most one Temporary Piston; (5) 14 pts: no additional constraints.

## Answer

[solution.cpp](solution.cpp) — sparse simulation: pistons are objects in a hash map of occupied cells; glue components are recomputed on demand from the current positions and side-glue rules; an activation computes the pushed set (the blocking piston's component plus the transitive blocking closure), translates it by one cell, and then extends the activator's head (permanently for `v`; for `>` the head retracts within the same second, so nothing persists). The activating piston itself never moves; if a push chain would run into the activator itself the activation is skipped (a configuration the statement does not cover). Each activation costs time proportional to the pistons it moves. Both samples reproduce exactly, including the sample's later activations addressing pistons at the positions this simulation moves them to.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
