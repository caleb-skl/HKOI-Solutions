# M1932 Cactus Path

Source: [HKOI Online Judge — M1932](https://judge.hkoi.org/task/M1932) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Count the simple paths in a cactus graph (connected, every edge in at most one simple cycle), with N ≤ M + 1 and M ≤ 3×10⁵. Paths are ordered sequences (both directions count) and single-vertex paths count. Answer modulo 1,000,000,007.

Samples: a triangle with a pendant vertex → 26; the 15-vertex example cactus from the statement → 1209.

## Answer

[solution.cpp](solution.cpp). Root a DFS tree; each back edge closes exactly one cycle whose vertices form a tree chain. Processing bottom-up, acc[u] counts the paths starting at u into finished directions, so adding a direction of size d at u creates d paths (u, descendant) plus d·acc[u] cross paths. A cycle is folded at its top vertex v: with h_i the downward path counts of the chain vertices (excluding the cycle), the ring contributes 2·Σ_{i<j} h_i·h_j internal paths (two arcs between any two chain vertices) and acts as a single direction of size 2·Σ h_j at v; chain edges are never added as ordinary child directions. The answer is 2·(unordered paths) + N. Verified on both samples and 120 random small cacti against complete path enumeration.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
