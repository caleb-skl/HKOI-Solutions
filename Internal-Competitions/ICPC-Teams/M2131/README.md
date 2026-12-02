# M2131 Bicycle Lanes

Source: [HKOI Online Judge — M2131](https://judge.hkoi.org/task/M2131) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams). From 2021 Mini Competition III.

## Problem

The city is a grid of streets X = k and Y = k for integers k. Walking costs W seconds per unit; cycling costs 1 second per unit but is allowed only on upgraded streets — the vertical streets with V | k and the horizontal streets with H | k. Given V, H, W (each 1 ≤ · ≤ 10⁹) and the start and target points (coordinates 0 ≤ · ≤ 10⁹, distinct), find the minimum travel time.

Samples: V = 5, H = 8, W = 5, (2, 17) → (18, 9) gives 34; (4, 10) → (15, 10) gives 19.

## Answer

[solution.cpp](solution.cpp). Filed from the holding area, where it was solved on 29 Nov 2026 before this task's group placement was known; the statement was re-verified against the live page on 30 Nov 2026 (identical across six loads). Any optimal route uses at most one cycled horizontal lane row and one cycled vertical lane column per direction of travel, so the optimum is the minimum over the lane rows/columns adjacent to the start and target (plus the pure-walking Manhattan route) of walk-to-lane + cycle + walk-from-lane; the closed form was checked against Dijkstra on all small grids there, and re-checked here on both samples and 60 random small instances against a grid-graph Dijkstra.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
