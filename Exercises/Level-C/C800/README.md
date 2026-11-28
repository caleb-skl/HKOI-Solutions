# C800 — Depth First Search

Source: https://judge.hkoi.org/task/C800 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a connected undirected graph with N vertices and M edges, perform a depth-first search from vertex 1 and output the DFS traversal (preorder). Whenever there is a choice of adjacent vertices, visit the one with the smaller index first.

## Input

The first line contains two integers N and M, the number of vertices and edges. Each of the next M lines contains two integers x_i and y_i, an edge between x_i and y_i. There are no repeated edges.

## Output

Output N lines of integers, the DFS traversal order, one vertex per line.

## Samples

Sample 1 input:
```
4 3
1 2
1 3
2 4
```
Sample 1 output:
```
1
2
4
3
```

Sample 2 input:
```
4 5
1 3
1 4
2 3
2 4
3 4
```
Sample 2 output:
```
1
3
2
4
```

## Constraints

1 ≤ N ≤ 10^5; N − 1 ≤ M ≤ min(2 × 10^5, N(N − 1)/2); 1 ≤ x_i, y_i ≤ N, x_i ≠ y_i.

## Notes

The page suggests raising Python's recursion limit; with N up to 10^5 a recursive DFS can still overflow the C stack, so the archived program simulates the recursion with an explicit stack of (vertex, next-neighbour-index) frames, which produces exactly the recursive preorder.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
