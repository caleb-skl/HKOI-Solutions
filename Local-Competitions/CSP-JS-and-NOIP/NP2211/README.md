# NP2211 — 假期計劃 (holiday)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2211). Time limit 2.000 s, memory 256 MB. File I/O: read from holiday.in, write to holiday.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

Vertex 1 is home; vertices 2..n are attractions with scores s_i ≤ 10¹⁸ (n ≤ 2500, m ≤ 10000). A leg between two vertices is feasible if they are connected by a path of at most k + 1 edges (at most k transfers, k ≤ 100); intermediate vertices are unrestricted and may repeat. Plan a tour home → A → B → C → D → home visiting four distinct attractions, maximising the sum of their scores. A feasible tour is guaranteed to exist.

Samples: 8-cycle with k = 1 → 27; a k = 0 example → 7.

## Answer

`solution.cpp` (C++17). BFS from every vertex gives the reachability matrix for distance ≤ k + 1. For each vertex v, precompute the top 3 attractions y ≠ v by score with reach[1][y] and reach[y][v] — the candidates for the outer vertices A (relative to B) and D (relative to C). Three entries suffice: in an optimal tour, if the true A were outside B's top 3, at most two of the three listed candidates can coincide with C or D, so one of them could replace A without decreasing the sum; symmetrically for D. Then enumerate the middle pair (B, C) with reach[B][C] and all combinations of A from B's list and D from C's list with all four distinct. O(n·(n + m) + n² · 9).

## Verification

Both samples reproduce. 69 random feasible instances (n ≤ 9) against brute force over all ordered 4-tuples of distinct attractions with BFS distances: 0 mismatches. (An earlier validation round reported 7 mismatches; all were traced to a bug in the brute force itself, which treated unreachable pairs — BFS distance −1 — as satisfying the distance bound. With the brute fixed, full agreement.)
