# M0833 Route Planning

Source: [HKOI Online Judge — M0833](https://judge.hkoi.org/task/M0833) · Standard I/O · Time limit 2.000 s · Memory limit 256 MB.

## Problem

A directed weighted graph has N photo spots and M one-way roads (u, v, w). Print the shortest path from S to T as `length: S ... T`, breaking ties by the lexicographically smallest node sequence; print `No Path` if there is none. Input: N M S T (10 ≤ N ≤ 1,000; 1 ≤ M ≤ 1,000,000; 1 ≤ w ≤ 100), then the roads. (The printed bound 1 ≤ S ≤ T ≤ N restricts inputs to S ≤ T.)

Samples: two graphs on 10 nodes from 5 to 9 → `5: 5 1 3 4 8 9` and `6: 5 1 2 3 4 8 9` — in each case another shortest route exists and the printed one is lexicographically smaller (5 2 … in the first; 5 1 3 … in the second).

## Answer

[solution.cpp](solution.cpp). Dijkstra from T on the reversed graph gives dist[v], the shortest distance from v to T. The lexicographically smallest shortest path is then built greedily: from the current node u, move to the smallest node v with an edge u → v satisfying w(u, v) + dist[v] = dist[u]; lexicographic order is decided position by position, and positive weights rule out prefix ambiguities (no shortest path passes through T early). Parallel edges collapse to their minimum weight, which is all the greedy test needs. S = T prints `0: S`. Verified against brute-force enumeration of simple paths on 80 random small graphs, including parallel edges and unreachable targets (0 mismatches); both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
