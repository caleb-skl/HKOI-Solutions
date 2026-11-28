# B210 — Bellman Ford

Source: https://judge.hkoi.org/task/B210 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a weighted directed graph of N nodes and M edges, find the shortest path distance from node 1 to all nodes, and determine whether there is a negative cycle reachable from node 1.

## Input

The first line contains two integers N and M. Each of the next M lines contains three integers u_i, v_i, w_i: a directed edge from u_i to v_i with weight w_i. The graph has no self loops or repeated edges.

## Output

The first line of output is Yes or No, indicating whether there exists a negative cycle reachable from node 1. The second line contains N integers d_i separated by a space. If the first line is Yes, output d_i = 0 for all nodes. Otherwise d_i is the shortest path distance from node 1 to node i, or 10^9 if node i is unreachable.

## Samples

Sample 1 input:
```
5 5
1 4 6
2 3 2
4 5 -3
1 5 4
4 2 1
```
Sample 1 output:
```
No
0 7 9 6 3
```

Sample 2 input:
```
3 2
2 3 -1
3 2 -1
```
Sample 2 output:
```
No
0 1000000000 1000000000
```

Sample 3 input:
```
4 4
1 2 3
2 3 2
3 4 -5
4 2 1
```
Sample 3 output:
```
Yes
0 0 0 0
```

## Constraints

2 ≤ N ≤ 10^4; 1 ≤ M ≤ min(10^4, N(N − 1)); −10^4 ≤ w_i ≤ 10^4.

## Notes

After N − 1 relaxation rounds, any edge that can still be relaxed from a reachable node proves a negative cycle reachable from node 1 (Sample 2's cycle is unreachable, so its distances stay at 10^9 and the answer is No). The description's per-node "-∞" question is collapsed by the Output section into a single Yes/No plus all-zero distances.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
