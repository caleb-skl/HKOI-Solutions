# M1742 Number of Spanning Trees

Source: [HKOI Online Judge — M1742](https://judge.hkoi.org/task/M1742) · Standard I/O, 1.0 s, 256 MB.

## Problem

Given a cactus graph (connected; any two simple cycles share at most one vertex) with N vertices and M edges, count its spanning trees modulo 998244353. Constraints: 1 ≤ N ≤ 10^6, N − 1 ≤ M ≤ 10^6; the graph is simple.

## Samples

```
5 vertices, a 4-cycle with a pendant edge -> 4
7 vertices, three triangles sharing one vertex -> 27
4 vertices, a path -> 1
11 vertices, cycles of lengths 5, 4, 3 -> 60
```

## Answer

[solution.cpp](solution.cpp) — In a cactus, every biconnected component is either a bridge (present in every spanning tree) or a simple cycle of length L, from which a spanning tree drops exactly one edge: L choices. The number of spanning trees is therefore the product of the cycle lengths. Cycles may share vertices, so they are enumerated directly rather than by components: an iterative DFS finds every back edge, and each back edge (u, v) closes exactly one simple cycle, of length depth[u] − depth[v] + 1. Verified against all four samples and against brute-force spanning-tree enumeration on 120 random small cacti.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
