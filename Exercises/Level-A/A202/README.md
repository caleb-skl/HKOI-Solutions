# A202 — Lowest Common Ancestor (LCA)

Source: https://judge.hkoi.org/task/A202 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a tree of N nodes rooted at node 1, answer Q queries (u, v): find the lowest common ancestor of u and v — the common ancestor furthest from the root, where an ancestor of a node includes the node itself.

## Input

The first line contains two integers N and Q. The following N − 1 lines each contain two integers u_i, v_i, an edge of the tree. Each of the following Q lines contains two integers u, v. The graph is a valid tree.

## Output

For each query, output the lowest common ancestor of u and v on a separate line.

## Samples

Sample 1 input:
```
6 4
1 2
2 3
1 4
3 5
3 6
5 6
3 4
3 5
2 6
```
Sample 1 output:
```
3
1
3
2
```

Sample 2 input:
```
8 4
1 2
2 3
2 4
4 5
4 6
3 7
7 8
8 4
5 6
1 7
5 3
```
Sample 2 output:
```
2
4
1
2
```

## Constraints

1 ≤ N, Q ≤ 10^5.

## Subtasks

Subtask 1 (20 points): N ≤ 10^2. Subtask 2 (20 points): N ≤ 10^3. Subtask 3 (60 points): N, Q ≤ 10^5.

## Notes

Binary lifting: lift the deeper node to the same depth, then lift both together from the largest jumps down, stopping just below the meeting point.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
