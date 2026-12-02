# M1622 Hyper Knight

Source: [HKOI Online Judge — M1622](https://judge.hkoi.org/task/M1622) · Standard I/O.

## Problem

On an (N+1) × M grid, row 0 is empty and the knight starts at (0, 1). Cell (i, j), 1 ≤ i ≤ N, holds a monster of strength a_ij (divisible by 4). Moving is free between empty cells; a monster is destroyed by attacking it from an adjacent empty cell, costing a_ij from the front (i−1, j), a_ij/2 from a side, or a_ij/4 from the back (i+1, j). Destroyed cells become passable. Find the minimum total cost to destroy all monsters. N × M ≤ 3 × 10^5, a_ij ≤ 10^9.

## Answer

[solution.cpp](solution.cpp). Choosing an attacker cell for every monster, where the attacker must be cleared earlier, is exactly a minimum spanning arborescence problem on the grid graph rooted at a row-0 supernode (edge u→v has the entry cost of v from u). It is solved with Edmonds' algorithm: online cycle contraction with union-find components and leftist heaps carrying the lazy weight adjustments. Note that a Prim-style greedy is NOT optimal here — killing a cheap frontier monster immediately can forfeit a much cheaper side/back entry unlocked by clearing its neighbour first (e.g. `16 80 16` in one row: greedy 72, optimum 64).

Validated against a textbook O(VE) Edmonds implementation on 210 random grids (0 mismatches) and stress-tested at N × M = 3 × 10^5 in the row, column and grid shapes (< 1 s each). Samples: `4 4` (1×2) → 6; `8 / 8` (2×1) → 16; `4 1000 / 4 4` → 260; `8 8 4 8` → 16.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
