# M26CA A Walk in the Park

Source: [HKOI Online Judge — M26CA](https://judge.hkoi.org/task/M26CA) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

An N×M park (corners (0,0), (N,0), (0,M), (N,M)) contains a fountain shaped as a strictly convex K-gon (vertices given counter-clockwise, strictly inside the park). For each of Q queries, Alice enters at (0, A) and must exit at (N, B), walking at speed 1 without entering the fountain; output the minimum time (absolute/relative error < 10⁻⁶). N, M ≤ 10⁹; K, Q ≤ 10⁵.

Samples: both tests reproduce exactly (test 1 day 1 is √40 + √8 = 9.152982445 via vertex (6,3)).

## Answer

[solution.cpp](solution.cpp). The shortest path around a convex obstacle is a polygonal chain through obstacle vertices, so per query: visibility graph on {S, T} ∪ polygon vertices + Dijkstra. A segment is visible iff it properly crosses no polygon edge (touching vertices is allowed, as the sample illustration confirms) and its midpoint is not strictly inside. Polygon boundary edges are always usable. Verified against an independent Python visibility-graph implementation on random convex polygons.

Note: an early research pass flagged test 1 day 1 as a sample error (9.152982445 vs a "recomputed" 9.153382447); that was an arithmetic slip in the research notes (√40 = 6.324555…, not 6.324955…). The printed sample is correct.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
