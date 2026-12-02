# M0911 Theseus and the Minotaur

Source: [HKOI Online Judge — M0911](https://judge.hkoi.org/task/M0911) · Standard I/O · Time limit 1.000 s · Memory limit 32 MB.

## Problem

An M-row × N-column maze is given by wall totals per cell (8 = top wall, 4 = right wall, 2 = bottom wall, 1 = left wall). Theseus must escape out of the maze while the Minotaur chases him. Each turn Theseus moves first — one step left, right, up or down — then the Minotaur moves twice; for each of its steps it takes a horizontal step that brings it closer to Theseus if one is possible, otherwise a vertical step that brings it closer if one is possible, otherwise it stops. Moves are blocked by walls. Print a shortest escape sequence: the number of steps P, then the P moves (L, R, U, D) separated by spaces; any shortest sequence is accepted.

Input order traps: the first line is `N M` (columns, then rows), the grid has M rows of N integers, and the Minotaur's coordinates (Rm, Cm) are given *before* Theseus's (Rt, Ct), all 1-based (row, column). (1 ≤ N, M ≤ 50.)

Sample: the 3×3 maze in the statement with the Minotaur at (1, 2) and Theseus at (3, 2) → `5` / `L R R U R` (the last step leaves through the unwalled right edge of cell (2, 3)).

## Answer

[solution.cpp](solution.cpp). Breadth-first search over states (Theseus cell, Minotaur cell): a Theseus step that leaves the maze through an unwalled boundary side is an escape; a step onto the Minotaur, or a Minotaur step onto Theseus, kills the branch; the Minotaur's two greedy steps are deterministic given Theseus's new cell. The path is reconstructed from the BFS distances and the stored move per state (the Minotaur's previous cell lies within two steps of its current one, which keeps memory inside the 32 MB limit). The statement leaves some things unsaid, resolved as follows and recorded here: escape means stepping out of the grid through a side with no wall; the Minotaur being unable to move on its first step also settles its second (nothing changes in between); staying in place is never used, since the output alphabet has no symbol for it; and when no escape exists this solution prints −1, which the statement does not specify. Verified against an independent Python implementation of the same rules (BFS lengths agree on 300 random mazes, and every output sequence was re-simulated to a genuine escape); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
