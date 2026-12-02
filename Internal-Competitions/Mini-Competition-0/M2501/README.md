# M2501 Love in the Labyrinth

Source: [HKOI Online Judge — M2501](https://judge.hkoi.org/task/M2501) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

On a 2×N ladder (2 ≤ N ≤ 10⁹) with the exit at (1,1) — reaching it counts as escaping — Psyche and Cupid start at distinct non-exit cells, may never share a cell, and Psyche must escape first, then Cupid. Minimise the total number of moves by both, or print `trapped` (case-sensitive) if impossible.

Samples: P(1,6), C(2,5), N=6 → `10`; P(1,9), C(1,6), N=9 → `15`.

## Answer

[solution.cpp](solution.cpp). It is never trapped (the ladder minus any one cell is connected, so Cupid can always park clear of Psyche's route). Waiting is free, so with dP, dC the Manhattan distances to (1,1): if dC ≥ dP, Psyche's shortest path never meets Cupid; if Psyche is on row 2 she can always choose where to step up and route a shortest path around the stationary Cupid. The only costly case is both on row 1 with Cupid strictly ahead (y₂ < y₁): Psyche's only shortest path is the row-1 corridor, and passing costs exactly 2 extra moves (Psyche detours via row 2, or Cupid sidesteps down and back). Answer = dP + dC + (2 in that case, else 0). Verified by BFS over all 250 start configurations for N = 2..6; both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
