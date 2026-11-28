# A101 — Lazy Propagation

Source: https://judge.hkoi.org/task/A101 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given an array a_1, ..., a_N, process Q operations: `1 l r x` — add x to each of a_l, ..., a_r; `2 l r` — output the sum of a_l, ..., a_r.

## Input

The first line contains two integers N and Q. The next line contains N integers a_1, ..., a_N, the initial values. Each of the following Q lines is one operation: `1 l r x` (1 ≤ l ≤ r ≤ N, 1 ≤ x ≤ 10^9) or `2 l r`.

## Output

For each type 2 operation, output the answer on a separate line.

## Samples

Sample 1 input:
```
8 5
3 1 4 1 5 9 2 6
2 4 7
1 4 7 5
2 6 7
1 1 5 2
2 2 5
```
Sample 1 output:
```
17
21
29
```

Sample 2 input:
```
3 5
1 2 3
2 1 3
1 1 2 8
2 1 2
2 2 3
2 1 3
```
Sample 2 output:
```
6
19
13
22
```

## Constraints

1 ≤ N, Q ≤ 10^5; 1 ≤ a_i ≤ 10^9.

## Subtasks

Subtask 1 (20 points): N, Q ≤ 10^2. Subtask 2 (20 points): N, Q ≤ 10^3. Subtask 3 (60 points): N, Q ≤ 10^5.

## Notes

A segment tree with lazy propagation: each node stores its segment sum and a pending addition tag, applied to children only when needed, giving O(log N) per operation. (The Input section says "the following N lines consist of the operations" — the operations number Q, not N.)

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
