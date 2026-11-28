# A300 — DAG DP

Source: https://judge.hkoi.org/task/A300 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a directed acyclic graph (DAG) with N vertices and M edges, count the number of distinct paths from vertex 1 to vertex N. Two paths are distinct if they differ in at least one vertex or edge. No modulo is given — the exact count is required.

## Input

The first line contains two integers N and M (2 ≤ N ≤ 2×10^5, 1 ≤ M ≤ 2×10^5). Each of the next M lines contains two integers u_i and v_i, a directed edge from u_i to v_i (u_i ≠ v_i). The graph is guaranteed to be a DAG.

## Output

Output a single integer: the number of distinct paths from vertex 1 to vertex N.

## Samples

Sample 1 input:
```
4 5
1 2
1 3
2 3
2 4
3 4
```
Sample 1 output:
```
3
```

Sample 2 input:
```
4 2
2 3
3 4
```
Sample 2 output:
```
0
```

Sample 3 input:
```
5 7
1 2
1 3
2 4
2 5
3 4
3 5
4 5
```
Sample 3 output:
```
4
```

## Constraints

2 ≤ N ≤ 2×10^5; 1 ≤ M ≤ 2×10^5; 1 ≤ u_i, v_i ≤ N, u_i ≠ v_i; the graph is a DAG.

## Notes

DP over a topological order: ways[1] = 1 and each vertex pushes its count along its outgoing edges; the answer is ways[N]. Python's arbitrary-precision integers handle the exact (unmodded) count. An earlier page version restricted edges to u_i < v_i with bounds 1 ≤ N, 0 ≤ M; the archived version follows the later statement (any DAG, 2 ≤ N, 1 ≤ M).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
