# A203 — Euler Tour: Subtree Query

Source: https://judge.hkoi.org/task/A203 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a tree of N nodes rooted at node 1, node i having value a_i, process Q operations: `1 x y` — set the value of node x to y; `2 x` — output the maximum value among all nodes in the subtree rooted at x (x and all its descendants).

## Input

The first line contains two integers N and Q. The next line contains N integers a_1, ..., a_N, the initial values. The following N − 1 lines each contain two integers u_i, v_i, an edge of the tree. Each of the following Q lines is one operation. The graph is a valid tree, and there is at least one type 2 operation.

## Output

For each type 2 operation, output the answer on a separate line.

## Samples

Sample 1 input:
```
6 5
3 1 4 1 5 2
1 2
2 3
1 4
3 5
3 6
2 3
2 6
1 5 1
2 3
2 1
```
Sample 1 output:
```
5
2
4
4
```

Sample 2 input:
```
9 6
5 1 6 2 9 3 6 1 4
1 2
2 3
2 4
4 5
4 6
3 7
7 8
7 9
2 3
1 7 8
2 3
2 2
1 5 4
2 1
```
Sample 2 output:
```
6
8
9
8
```

## Constraints

2 ≤ N ≤ 10^5; 1 ≤ Q ≤ 10^5; 1 ≤ a_i ≤ 10^9.

## Notes

An Euler tour (entry/exit times from an iterative DFS) flattens each subtree into a contiguous array range, so a subtree maximum query becomes a range maximum query with point updates, handled by a segment tree. The page's Sample 1 explanation literally prints "sub4ree" once — a typo on the page.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
