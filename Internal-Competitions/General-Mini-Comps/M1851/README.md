# M1851 Driver

Source: [HKOI Online Judge — M1851](https://judge.hkoi.org/task/M1851) · Standard I/O, 1.000 s, 256 MB.

## Problem

Undirected connected simple graph (N ≤ 5×10^5, M ≤ 5×10^5, edge lengths ≤ 10^9). Find the shortest trail from A to C that visits B (A, B, C distinct), using no edge twice — vertices may repeat. Output the length, or `Boring trip` if impossible.

## Samples

```
6 7 1 3 6 + edges -> 42
5 4 1 5 3, path graph -> Boring trip
```

## Answer

[solution.cpp](solution.cpp) — The trail splits at B into two edge-disjoint paths A→B and B→C; reversing the second gives two edge-disjoint paths into B (from A and from C), a 2-unit min-cost flow solved by successive shortest paths. First a full Dijkstra from A (no early exit — the distances double as potentials). Then a Dijkstra from C in the residual graph: edges of the A→B path reverse with cost −w, all other edges keep cost w; with distA as potentials every reduced cost is ≥ 0 (exactly 0 on the reversed path edges). Sending flow both ways along one edge would cancel and only add cost, so the doubled-arc model is exact. The answer is d(A, B) + d_residual(C, B); if the second Dijkstra cannot reach B the trip is impossible. Verified against the samples and an exhaustive simple-path-pair search on 150 random small graphs.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
