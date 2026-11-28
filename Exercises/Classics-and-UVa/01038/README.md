# 01038 — Preorder Tree Traversal

Source: https://judge.hkoi.org/task/01038 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a tree with N nodes (IDs 1 to N) and a root R, output the preorder traversal of the tree. When a node has multiple children, visit them in ascending order of their IDs.

## Input

The first line is N (1 ≤ N ≤ 100). The second line is R (1 ≤ R ≤ N). The following N − 1 lines are the edges of the tree, each a pair of connected node IDs.

## Output

One line containing the preorder traversal, with node IDs separated by single spaces.

## Samples

Sample 1 input:
```
7
3
1 2
6 2
3 5
2 7
2 3
4 5
```
Sample 1 output:
```
3 2 1 6 7 5 4
```

## Constraints

1 ≤ N ≤ 100; 1 ≤ R ≤ N.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
