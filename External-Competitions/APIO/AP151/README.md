# AP151 Bali Sculptures

Source: [HKOI Online Judge — AP151](https://judge.hkoi.org/task/AP151) · APIO 2015 · Time limit: 1.000 s · Memory limit: 64 MB

## Problem

A row of N sculptures has heights Y_1, …, Y_N. The row is partitioned into consecutive groups, the number of groups being at least A and at most B. Minimise the bitwise OR of the group sums.

## Input

The first line contains N, A and B. The second line contains Y_1, …, Y_N (0 ≤ Y_i ≤ 1,000,000,000).

## Output

One integer: the minimum possible bitwise OR of the group sums.

## Samples

Input:
```
6 1 3
8 1 2 1 5 4
```
Output:
```
11
```

## Subtasks

1. (9 points) N ≤ 20.
2. (16 points) N ≤ 50, B ≤ 20, Y_i ≤ 10.
3. (21 points) N ≤ 100, A = 1, Y_i ≤ 20.
4. (25 points) N ≤ 100.
5. (29 points) N ≤ 2000, A = 1.

## Answer

[solution.py](solution.py) — for A = 1, build the answer mask bit by bit from the top: a mask X is feasible iff the row splits into at most B groups whose sums use only bits inside X (checked by a min-groups DP), and dropping every droppable bit from high to low yields the minimum achievable OR. For A ≥ 2, DP over (groups used, prefix length) stores the achievable OR values, pruned to their minimal elements since a value whose bits contain another's is dominated. Verified on the sample and against brute-force enumeration of all partitions on 250 random small instances.

---
*Statement summarised from the task page. Copyright APIO 2015 Indonesia organizer. Task used under fair use as a license was not specified.*
