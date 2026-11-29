# AP121 Dispatching

Source: [HKOI Online Judge — AP121](https://judge.hkoi.org/task/AP121) · APIO 2012 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A company has N employees forming a tree: employee i has manager B_i (B_i = 0 for the root, otherwise B_i < i), salary C_i and leadership L_i. There is a budget M. Choose one employee as the manager of a project and dispatch a subset of the employees in that manager's subtree — the manager themself may stay undispatched — such that the total salary of the dispatched employees does not exceed M. The profit is the number of dispatched employees multiplied by the manager's leadership. Maximise the profit.

## Input

The first line contains N and M (the budget). Each of the next N lines contains B_i, C_i and L_i for employee i.

## Output

One integer: the maximum profit.

## Samples

Input:
```
5 4
0 3 3
1 3 5
2 2 2
1 2 4
2 3 1
```
Output:
```
6
```

## Subtasks

1. (30 points) N ≤ 3000.
2. (70 points) N ≤ 100000, 1 ≤ M ≤ 10^9, 1 ≤ C_i ≤ M, 1 ≤ L_i ≤ 10^9.

## Answer

[solution.py](solution.py) — DFS with small-to-large merging: each node keeps a max-heap of the salaries selected in its subtree, dropping the most expensive whenever the sum exceeds the budget; at node u the kept count times L_u is a candidate answer. (The manager's own salary sits in the heap like anyone else's, which is exactly the "manager need not be dispatched" rule.) Verified on the sample and against a sorted-subtree brute force on 120 random instances.

---
*Statement summarised from the task page. Copyright APIO organizer. Task used under fair use as a license was not specified.*
