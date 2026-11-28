# B200 — Breadth First Search

Source: https://judge.hkoi.org/task/B200 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a connected undirected graph of N nodes and M edges, perform a breadth-first search starting from node 1. The first node visited is node 1. When there are multiple neighbours to be visited, visit them in increasing order of node number.

## Input

The first line contains two integers N and M. Each of the next M lines contains two integers u_i and v_i, an edge connecting nodes u_i and v_i. The graph is connected and has no self loops or repeated edges.

## Output

Output N lines: the i-th line contains the i-th visited node in the BFS traversal.

## Samples

Sample 1 input:
```
4 3
1 3
1 4
2 3
```
Sample 1 output:
```
1
3
4
2
```

Sample 2 input:
```
5 5
1 4
4 3
3 2
2 5
5 1
```
Sample 2 output:
```
1
4
5
3
2
```

## Constraints

2 ≤ N ≤ 10^5; 1 ≤ M ≤ 2 × 10^5; 1 ≤ u_i, v_i ≤ N.

## Notes

Neighbours are enqueued in increasing order and marked visited at enqueue time, which produces exactly the traversal order the statement asks for.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
