# A414 — Minimum Cut: Maximum Weight Closure

Source: https://judge.hkoi.org/task/A414 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a directed graph G = (V, E), a closure is a set C ⊆ V such that for every edge (u, v) ∈ E, if u ∈ C then v ∈ C. Each vertex v has a weight W_v (possibly negative). Find a closure of maximum total weight, and output any one such closure.

## Input

The first line contains two integers N and M (1 ≤ N ≤ 10000, 0 ≤ M ≤ 50000). The second line contains N integers W_1, ..., W_N (−10^6 ≤ W_i ≤ 10^6). Each of the next M lines contains u and v: a directed edge from u to v.

## Output

The first line contains the maximum total weight. The second line contains k, the number of vertices in the closure. The third line contains the k vertex indices (any order; the line is empty when k = 0). Any valid maximum weight closure is accepted.

## Samples

Sample 1 input:
```
6 6
8 12 -20 5 -9 -10
1 2
3 2
1 5
2 6
5 4
5 6
```
Sample 1 output:
```
7
3
2 4 6
```

Sample 2 input:
```
3 3
4 2 -5
1 2
2 3
3 1
```
Sample 2 output:
```
1
3
1 2 3
```

Sample 3 input:
```
1 0
73
```
Sample 3 output:
```
73
1
1
```

Sample 4 input:
```
3 0
-1 -3 -2
```
Sample 4 output:
```
0
0

```

## Constraints

1 ≤ N ≤ 10000; 0 ≤ M ≤ 50000; −10^6 ≤ W_i ≤ 10^6.

## Notes

The classic reduction to a minimum cut: an arc source → v of capacity W_v when W_v > 0, an arc v → sink of capacity −W_v when W_v < 0, and an infinite-capacity arc for every precedence edge u → v. A finite s–t cut then corresponds exactly to a closure, the maximum closure weight is (sum of positive weights) − (min cut), and the closure itself is the set of vertices reachable from the source in the residual graph after a max flow.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
