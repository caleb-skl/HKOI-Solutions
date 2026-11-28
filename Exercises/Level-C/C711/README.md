# C711 — Sorting with associated data

Source: https://judge.hkoi.org/task/C711 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There are N diners; the i-th diner arrives at time A_i and their name is S_i. Sort the diners by arrival time A_i in ascending order, keeping the original order among diners with equal times (a stable sort).

## Input

The first line contains a single integer N. Each of the following N lines contains a string S_i (the name) and an integer A_i (the arrival time).

## Output

Output N lines: the diners in sorted order. The page's Output section says only "the names", but its sample output shows each name followed by its A_i, and the sample is followed here.

## Samples

Sample 1 input:
```
5
charlie 3
bobby1 2
alice 2
bobby2 4
bobby2 3
```
Sample 1 output:
```
bobby1 2
alice 2
charlie 3
bobby2 3
bobby2 4
```

## Constraints

1 ≤ N ≤ 10^6; 1 ≤ A_i ≤ 10^9. Subtasks: (10 points) N ≤ 10^3, all A_i distinct; (30 points) N ≤ 10^5, all A_i distinct; (60 points) no additional constraints.

## Notes

Python's built-in sort is stable, so sorting by arrival time alone preserves the input order of equal-time diners, exactly as required.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
