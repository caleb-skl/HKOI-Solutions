# M2413 Travelling by Bus

Source: [HKOI Online Judge — M2413](https://judge.hkoi.org/task/M2413) · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Macau is a tree of N nodes with weighted edges (weight = travel time). B bus routes run: route i travels in one direction along the simple path from x_i to y_i, departing x_i at times d_i + m·k_i for every integer m (buses already run before time 0). You start at node S at time 0 and may only travel by bus: board a route at any node on its path when a bus passes (departure time from x_i plus the distance from x_i to that node), ride it to a later node on the path, alight, and transfer freely (transfers take no time; waiting is allowed). Find the earliest arrival time at T, or −1 if impossible.

## Input

First line: N B. Then N−1 lines u_i v_i w_i (tree edges). Then B lines x_i y_i k_i d_i. Last line: S T.

## Output

One integer: the earliest arrival time at T, or −1.

## Samples

Input:
```
8 4
1 2 3
1 3 4
2 4 5
3 5 1
3 6 2
3 7 3
5 8 2
2 7 5 0
4 5 3 2
5 8 10 3
6 8 20 1
2 8
```
Output:
```
15
```
(Route 1 from node 2 at t = 0 to node 3 at t = 7; wait; route 2 from node 3 at t = 8 to node 5 at t = 9; wait; route 3 from node 5 at t = 13 to node 8 at t = 15.)

Input:
```
6 1
1 2 3
2 3 1
4 3 4
4 5 1
5 6 5
1 5 5 3
3 5
```
Output:
```
7
```

Input: the same with `5 3` as the last line. Output:
```
-1
```

## Constraints

2 ≤ N ≤ 2×10^5; 1 ≤ B ≤ 2×10^5; 1 ≤ w_i, k_i ≤ 10^9; 0 ≤ d_i < k_i; x_i ≠ y_i; S ≠ T. Subtasks: (1) 7 pts: B = 1, the tree is a path; (2) 14 pts: B = 1; (3) 24 pts: N, B ≤ 200; (4) 14 pts: N, B ≤ 2000, path tree; (5) 14 pts: N, B ≤ 2000; (6) 27 pts: no additional constraints.

## Answer

[solution.cpp](solution.cpp) — Dijkstra over stops (waiting is allowed and buses are FIFO, so earliest-arrival Dijkstra applies): when a node u is finalised at time t, each route through u is boarded at the smallest passing time ≥ t (computed from d, k and the distance from the route's start), and every later node on the route's path is relaxed with boarding time + distance along the path. Route paths are enumerated explicitly at input time, so the running time is proportional to the total path length in the worst case — comfortable for the N, B ≤ 2000 subtasks. Verified on all three samples and against an independent on-bus-state Dijkstra on random small trees.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
