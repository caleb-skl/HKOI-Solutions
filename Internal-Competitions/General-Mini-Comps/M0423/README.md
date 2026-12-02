# M0423 Running Course

Source: [HKOI Online Judge — M0423](https://judge.hkoi.org/task/M0423) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

A town has N junctions (3 ≤ N ≤ 200) and M bidirectional roads (3 ≤ M ≤ 19,900, at most one per pair) with lengths 1–1,000. Find the shortest circular course — a simple cycle of at least 3 distinct junctions — and print its total length. At least one cycle is guaranteed.

Sample: roads 1-2 (10), 1-3 (2), 3-2 (2), 4-2 (1), 4-3 (3), 5-6 (5) → `6` (the triangle 2–3–4).

## Answer

[solution.cpp](solution.cpp). For each source s, run Dijkstra and take a shortest-path tree. For every road (u, v, w) with u, v ≠ s whose tree paths from s meet only at s (checked by LCA in the tree), dist[u] + w + dist[v] is a simple cycle through s, and the shortest cycle through s is attained by such a candidate; the answer is the minimum over all s. Verified against exhaustive simple-cycle enumeration on random small graphs; the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
