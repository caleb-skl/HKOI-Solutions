# B215 — Graph Modelling: Super Node

Source: https://judge.hkoi.org/task/B215 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a weighted undirected graph of N nodes and M edges, and K selected hub nodes, find the minimum total weight of a set of edges that connects every node to the hubs (every node's component must contain at least one hub).

## Input

The first line contains three integers N, M and K. The second line contains K integers a_1, ..., a_K, the selected hub nodes (all distinct). Each of the next M lines contains three integers u_i, v_i, w_i: an edge connecting u_i and v_i with weight w_i. The graph is connected and has no self loops or repeated edges.

## Output

Output the minimum total weight needed to connect all nodes to the hubs.

## Samples

Sample 1 input:
```
4 4 1
1
1 2 4
1 3 9
1 4 4
3 4 5
```
Sample 1 output:
```
13
```

Sample 2 input:
```
7 7 3
1 4 7
1 2 4
2 3 6
2 4 6
1 5 5
5 6 2
6 7 5
1 4 8
```
Sample 2 output:
```
17
```

## Constraints

2 ≤ N ≤ 10^5; 1 ≤ M ≤ 2 × 10^5; 1 ≤ K ≤ N; 1 ≤ w_i ≤ 10^4.

## Notes

Modelling the hubs as one super node turns the problem into an MST computation on the contracted graph: Kruskal's algorithm with all hubs pre-united in the DSU. With K = 1 this reduces to the ordinary MST weight (Sample 1: 13). Exactly N − K edges are chosen.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
