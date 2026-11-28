# B214 — Minimum Spanning Tree

Source: https://judge.hkoi.org/task/B214 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a connected weighted undirected graph of N nodes and M edges, find a minimum spanning tree (MST) of the graph.

## Input

The first line contains two integers N and M. Each of the next M lines contains three integers u_i, v_i, w_i: an edge connecting u_i and v_i with weight w_i. The graph is connected and has no self loops or repeated edges.

## Output

Output N − 1 lines, each containing two integers u_i v_i: the edges of an MST. The order of the lines and of the two integers in each line does not matter, and the MST need not be unique.

## Samples

Sample 1 input:
```
5 6
1 2 2
2 3 8
2 4 6
1 5 4
1 4 6
4 3 3
```
Sample 1 output:
```
1 2
4 3
1 5
1 4
```

Sample 2 input:
```
8 11
1 2 5
2 3 7
1 4 8
3 5 6
4 6 9
5 7 2
1 8 5
6 2 1
7 3 3
7 8 1
1 6 8
```
Sample 2 output:
```
2 1
6 2
8 1
7 8
5 7
3 7
4 1
```

## Constraints

2 ≤ N ≤ 10^5; 1 ≤ M ≤ 2 × 10^5; 1 ≤ w_i ≤ 10^4.

## Notes

Kruskal's algorithm with a disjoint set union. The judge accepts any MST (the page's Samples 1 and 2 show two different valid answers for the same input); the archived program's edge order may differ from both.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
