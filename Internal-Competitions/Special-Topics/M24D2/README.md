# M24D2 SPFA Battle / Optimization Phase

Source: Internal Competitions / Special Topics — M24D2 SPFA Battle / Optimization Phase. Function task, C++20 only, 1.500 s / 256 MB.

## Problem

Implement `spfa(N, M, E)` in the provided `Submission` class: given a directed weighted graph (edges `E_i = (U_i, V_i, W_i)`), return the array D of shortest distances from node 1, with −1 for unreachable nodes. The procedure may be called multiple times. The page states no explicit bounds for N, M or W; its sample input is the same 4-vertex, 5-edge graph as the Hacking Phase pages but with the large edge printed as 10^13 (the sibling pages print 10^12 and bound `w ≤ 10^12` — the discrepancy is on the pages, not in this archive). Judging: an incorrect implementation, or one that does not run in O(E) on random graphs, scores 0; otherwise the implementation is run against all Phase 1 hack cases and scores 1 point per case finished within 0.5 s.

## Answer

Every hack graph from the Hacking Phase has non-negative weights (`0 ≤ w ≤ 10^12` by that phase's statement, and the sample grader's own correctness reference is a Dijkstra implementation), so the "optimized SPFA" here is simply **Dijkstra's algorithm with a binary heap** — immune to every SPFA hack by construction, O(E log V), with fresh state per call. It mirrors the reference's arithmetic (INF = 2^60, strict `<` relaxation, each vertex settled once) so results agree exactly, including on unreachable vertices.

Validated with the official sample grader downloaded from the task page: the sample input passes (`OK: 0.000s`, including the grader's 100 random small-graph correctness checks), and on the full M24D1 hack graph (N = 249,999, M = 499,994) the whole grader run — reference Dijkstra, stress tests, and this implementation — takes 0.172 s.

File: `solution.cpp` (C++20, in the judge's template format).
