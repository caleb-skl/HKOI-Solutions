# M24BJ Jumping Frog

Source: [HKOI Online Judge — M24BJ](https://judge.hkoi.org/task/M24BJ) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

On an N × M grid (2 ≤ N·M ≤ 5×10⁴) with A_ij = −1 marking obstacles and A_ij ≥ 0 otherwise, a frog starts at (sx, sy) with power 1 and must reach (ex, ey) in the minimum number of jumps, or report −1. A jump moves exactly `power` cells in a cardinal direction; landing on a cell with value k lets the frog raise its power to k (never decrease). One printed sentence says the frog "cannot pass or land on obstacle cells", but Sample 1's printed optimal path jumps *over* obstacle cells (e.g. (4,1) → (1,1) passes over (2,1) = −1), so only the destination is checked — in bounds and not an obstacle.

Samples: a 5×5 grid → 8 (path printed on the page); a 3×5 grid → 10 ("can only walk the long way around"); a 4×4 grid → −1.

## Answer

[solution.cpp](solution.cpp) runs a 0-1 BFS over states (cell, power): power-up edges (raise the power to the current cell's value) cost 0 jumps, jump edges to the four cells at distance `power` cost 1. Powers are restricted to 1 and the distinct cell values below max(N, M) — a power of max(N, M) or more has no in-bounds destination in any direction and is a dead end, so such values are never taken. The first time the target cell is popped, its distance is minimal. Verified on all three samples and 200 random small grids against an independently written state-graph Dijkstra.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
