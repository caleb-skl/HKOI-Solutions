# B213 — Graph Modelling: Layered Graph

Source: https://judge.hkoi.org/task/B213 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a weighted undirected graph of N nodes and M edges, you may select at most K edges and change their weight to 0. Find the shortest path distance from node 1 to node T after the modification, where T is the fourth integer of the input (see the Notes).

## Input

The first line contains four integers N, M, K and T. Each of the next M lines contains three integers u_i, v_i, w_i: an edge connecting u_i and v_i with weight w_i. The graph is connected and has no self loops or repeated edges.

## Output

Output the shortest path distance from node 1 to node T after modifying at most K edges (or -1 if unreachable, which cannot happen in a connected graph).

## Samples

Sample 1 input:
```
5 5 0 3
4 2 2
5 2 6
3 1 8
1 2 4
2 3 1
```
Sample 1 output:
```
5
```

Sample 2 input:
```
5 5 1 3
4 2 2
5 2 6
3 1 8
1 2 4
2 3 1
```
Sample 2 output:
```
0
```

## Constraints

2 ≤ N ≤ 10^5; 1 ≤ M ≤ 2 × 10^5; 0 ≤ K ≤ 10; 1 ≤ w_i ≤ 10^4.

## Notes

The statement never explains the fourth input integer T: the Description says the target is node N, but both samples have T = 3 and their explanations compute the distance from node 1 to node 3 (with N = 5, the distance to node 5 would be 10, not 5) — so the target is T, and the archived program follows the samples. Sample 1's explanation also mis-states its own path ("1 → 3 → 2 ... 5"; the path of total 5 is 1 → 2 → 3 with weights 4 + 1). The Output line's "unreachable from the selected nodes" is leftover boilerplate; the graph is guaranteed connected. The layered graph runs Dijkstra over (node, number of zeroed edges) states, K ≤ 10.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
