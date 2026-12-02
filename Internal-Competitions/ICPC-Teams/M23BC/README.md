# M23BC Cycling on Odd Cycle

Source: [HKOI Online Judge — M23BC](https://judge.hkoi.org/task/M23BC) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Given a directed graph (2 ≤ N ≤ 2×10⁵ cities, 1 ≤ M ≤ 2×10⁵ one-way roads, no repeated (u, v) pair, no self-loops), find a directed cycle through an odd number of distinct cities, or report that none exists. Output "Yes", the cycle length K, and the cities in order; or "No". Any valid cycle is accepted.

Samples: a 3-city DAG → `No`; a 6-city graph with a 5-cycle → `Yes`, 5, `3 4 5 1 2`.

## Answer

[solution.cpp](solution.cpp). Build the bipartite double cover with vertices (v, 0), (v, 1) and an edge (u, p) → (v, 1−p) for each road u → v. A path from (v, 0) to (v, 1) projects to an odd closed walk at v, and by the cover's parity-flip automorphism the two copies of v are mutually reachable exactly when they share an SCC (Kosaraju). If no vertex qualifies, the answer is No. Otherwise a BFS path in the cover gives an odd closed walk, and a stack reduction that repeatedly deletes even cycles (each deletion preserves the walk's odd parity) leaves a simple odd cycle. Verified on both samples and 300 random small digraphs against a brute-force simple-cycle search, with every Yes answer checked for validity (distinct cities, all roads present, odd length).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
