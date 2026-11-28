# 01010 — Diamond Chain

Source: https://judge.hkoi.org/task/01010 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

cx is awarded a chain of diamonds; diamond i has value v_i. He removes a consecutive part of zero or more diamonds and keeps the rest so that the sum of the values kept is maximum. (As the sample and its figure show, the kept part is a single consecutive segment of the chain; removing everything, with sum 0, is allowed.)

## Input

The first line contains an integer N (1 ≤ N ≤ 100000). The second line contains N integers v_i (−1000 ≤ v_i ≤ 1000).

## Output

Output one integer: the maximum sum of values of diamonds kept (0 if all are removed).

## Samples

Sample 1 input:
```
8
-8 5 10 -2 6 3 -4 -1
```
Sample 1 output:
```
22
```

## Constraints

1 ≤ N ≤ 100000; −1000 ≤ v_i ≤ 1000.

## Notes

The wording "remove a consecutive part and keep the remaining part" would literally leave two pieces (total minus a minimum sub-array); the sample and figure show the kept diamonds forming one consecutive segment (5, 10, −2, 6, 3), so the task is the maximum sub-array sum with the empty segment allowed — Kadane's algorithm with the running sum floored at 0.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
