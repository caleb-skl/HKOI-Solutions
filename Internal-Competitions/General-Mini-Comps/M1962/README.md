# M1962 Planar Game

Source: [HKOI Online Judge — M1962](https://judge.hkoi.org/task/M1962) · Standard I/O, 1.000 s, 256 MB.

## Problem

On an R × C grid of dots (R, C ≤ 10^5, R × C ≤ 10^5) a polyline of Q ≤ 10^5 axis-aligned segments is drawn (joined end-to-end; segments may cross, touch and overlap). Together with the border of the grid — the rectangle through (0, 0), (C−1, 0), (0, R−1), (C−1, R−1), regarded as a frame — how many bounded regions (faces) does the drawing enclose?

## Sample

Sample 2's polyline forms the rectangle (0, 0), (0, 3), (2, 3), (2, 0) on a 5 × 4 grid plus a segment from (0, 0) to (0, 3) overlapping one side; the answer is 2 — the rectangle's interior and the rest of the frame's interior (overlapping segments create no extra regions). The other samples give 1 and 0. (The statement prints the constraint "0 ≤ y1, y1 < R" — y1 twice; read y2.)

## Answer

[solution.cpp](solution.cpp) — Every segment and the frame lie on grid lines, and horizontal/vertical grid lines meet only at dots, so the drawing is exactly a subgraph of the unit-edge grid graph: split each segment into unit edges between neighbouring dots (crossings and junctions are dots; overlaps collapse). Euler's formula F = E − V + C + 1 then gives the bounded faces directly as **E − V + C**, counting only dots touched by an edge (an untouched dot would add 1 to both V and C and cancel). Covered unit edges are marked with per-row / per-column interval sweeps plus a disjoint-set union over dots — O(R × C α + Q log Q) overall. Degenerate grids (R = 1 or C = 1) correctly give 0.

Verified against an independent method — flood-filling the unit cells, whose connected components under unmarked-edge adjacency are exactly the bounded faces — on the sample geometry and 300 random polylines.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
