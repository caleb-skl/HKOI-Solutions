# M23BF Factory Maintenance

Source: [HKOI Online Judge — M23BF](https://judge.hkoi.org/task/M23BF) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

N stations (3 ≤ N ≤ 10⁵) are joined by exactly N production lines forming a connected simple graph (hence exactly one cycle). A worker at station w maintains w and all its neighbours. Output the minimum number of workers so that every station is maintained — the minimum dominating set size.

Samples: a triangle with a leaf (edges 1-2, 2-3, 1-3, 1-4) → 1; a triangle → 1.

## Answer

[solution.cpp](solution.cpp). Leaf stripping isolates the unique cycle. A tree DP with three states per vertex — A: vertex selected; B: not selected but covered by a child; C: not selected and not covered by any child (its parent must cover it) — is evaluated bottom-up over the branches hanging off the cycle, giving each cycle vertex three values f0 = A, f1 = B, f2 = C. A ring DP over the cycle (tracking the first two states for the wrap-around checks) then combines them: a vertex in state 2 needs a cycle neighbour in state 0. Everything is O(N). Verified on both samples and 200 random unicyclic graphs against subset brute force, plus the 7-cycle (answer 3).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
