# B211 — Floyd Warshall

Source: https://judge.hkoi.org/task/B211 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a weighted directed graph as an N × N adjacency matrix, find the shortest path distance between every pair of nodes. The shortest path from a node to itself is 0. In the matrix, w_ij = 0 with i ≠ j means there is no edge from i to j.

## Input

The first line contains an integer N. The next N lines each contain N integers w_ij, the weight of the edge from node i to node j (0 ≤ w_ij ≤ 10^4); w_ij = 0 and i ≠ j means no edge.

## Output

Output N lines, each containing N integers separated by a space: the shortest path distance from node i to node j, or -1 if node j is unreachable from node i.

## Samples

Sample 1 input:
```
4
0 0 0 0
0 0 1 0
5 8 0 5
0 1 0 0
```
Sample 1 output:
```
0 -1 -1 -1
6 0 1 6
5 6 0 5
7 1 2 0
```

## Constraints

2 ≤ N ≤ 400.

## Notes

The Description mentions "M edges" and multiple edges between two nodes, but the Input is only the adjacency matrix — there is no M in the input. Rows whose distance to the intermediate node k is infinite are skipped, which keeps sparse instances fast; all weights here are non-negative.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
