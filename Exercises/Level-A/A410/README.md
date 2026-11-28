# A410 — Maximum Flow

Source: https://judge.hkoi.org/task/A410 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are given a flow network with N vertices and M directed edges, each with a capacity. The flow starts at source S and ends at sink T. Determine the maximum flow from S to T.

## Input

The first line contains four integers N, M, S, T (2 ≤ N ≤ 200, 1 ≤ M ≤ 500, S ≠ T). Each of the next M lines contains U_i, V_i, C_i: a directed edge from U_i to V_i with capacity C_i (0 ≤ C_i ≤ 100). Multiple edges are permitted.

## Output

Output a single integer: the maximum flow.

## Samples

Sample 1 input:
```
4 5 4 3
4 2 30
4 3 20
2 3 20
2 1 30
1 3 30
```
Sample 1 output:
```
50
```

Sample 2 input:
```
6 8 1 6
1 2 5
1 3 4
3 2 3
2 4 6
3 5 1
4 5 8
4 6 5
5 6 3
```
Sample 2 output:
```
7
```

## Constraints

2 ≤ N ≤ 200; 1 ≤ M ≤ 500; 0 ≤ C_i ≤ 100; multiple edges permitted.

## Notes

Dinic's algorithm: repeated BFS level graphs and blocking flows. Capacities are small (≤ 100) but Dinic handles the general case directly.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
