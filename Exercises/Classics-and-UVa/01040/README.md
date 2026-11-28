# 01040 — Tree Recovery

Source: https://judge.hkoi.org/task/01040 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given the preorder and inorder traversals of a binary tree whose nodes are numbered 1 to N, construct and output its postorder traversal.

## Input

The first line is N (1 ≤ N ≤ 100000). The second line contains N integers: the preorder traversal. The third line contains N integers: the inorder traversal.

## Output

One line containing the postorder traversal, with node IDs separated by single spaces.

## Samples

Sample 1 input:
```
9
3 5 7 4 2 8 1 6 9
7 5 4 3 8 2 6 1 9
```
Sample 1 output:
```
7 4 5 8 6 9 1 2 3
```

## Constraints

1 ≤ N ≤ 100000; the nodes are numbered 1 to N.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
