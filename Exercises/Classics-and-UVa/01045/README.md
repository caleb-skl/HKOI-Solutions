# 01045 — Number of Paths

Source: https://judge.hkoi.org/task/01045 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

In a social network, there are N nodes (numbered from 1 to N). Each node can have an edge to another node, but not to itself. Two nodes may have edges between each other or not. This kind of network can be represented by an adjecency matrix A. (The element in row i column j of matrix A is 1 if node i has an edge to node j, and 0 otherwise.) The task is to find the number of paths.

For example, consider the network with 4 nodes, with the following adjecency matrix:
```
0 1 0 0
0 0 1 0
0 0 0 0
1 1 0 0
```
The number of paths is given by the matrix:
```
0 1 1 0
0 0 1 0
0 0 0 0
1 2 2 0
```

## Input

The first line of the input contains an integer N (1 ≤ N ≤ 30). The next N lines, each containing N integers (0 or 1) separated by spaces, representing the adjecency matrix A.

## Output

Output N lines, each containing N integers separated by spaces.

## Samples

Sample 1 input:
```
4
0 1 0 0
0 0 1 0
0 0 0 0
1 1 0 0
```
Sample 1 output:
```
0 1 1 0
0 0 1 0
0 0 0 0
1 2 2 0
```

## Constraints

1 ≤ N ≤ 30.

## Notes

The statement on the judge page ends mid-sentence ("The task is to find the number of paths") and never defines the term; the example is the only elaboration. As the example shows, the required matrix counts all paths of length ≥ 1 between each pair of nodes, i.e. it is A + A² + A³ + … (entry (4,2) = 2 counts 4→2 and 4→1→2). Such counts are finite only when the directed graph is acyclic; the page does not state this, but the archived program assumes the test data is acyclic, as in the example, and counts paths by dynamic programming over a topological order.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
