# A200 — Tree Diameter

Source: https://judge.hkoi.org/task/A200 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a tree of N nodes, find the number of nodes on a diameter of the tree (a simple path with the maximum number of nodes; there may be more than one diameter).

## Input

The first line contains an integer N. Each of the following N − 1 lines contains two integers u_i, v_i, the endpoints of an edge. The graph is a valid tree.

## Output

Output a single integer, the number of nodes on a diameter of the tree.

## Samples

Sample 1 input:
```
6
1 2
2 3
1 4
3 5
3 6
```
Sample 1 output:
```
5
```

Sample 2 input:
```
9
1 2
1 3
2 4
4 5
5 8
2 6
6 7
7 9
```
Sample 2 output:
```
7
```

## Constraints

2 ≤ N ≤ 10^5.

## Subtasks

Subtask 1 (20 points): N ≤ 10^2. Subtask 2 (20 points): N ≤ 10^3. Subtask 3 (60 points): N ≤ 10^5.

## Notes

Two breadth-first searches: a farthest node from an arbitrary start is one end of a diameter, and a farthest node from it is the other end.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
