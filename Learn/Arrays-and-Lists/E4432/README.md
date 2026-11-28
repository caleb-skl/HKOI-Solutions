# E4432 — First Appearances

Source: https://judge.hkoi.org/task/E4432 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are given a list of n integers. Print each distinct integer once, in the order it first appears in the list; repeated integers are printed only once and later copies are skipped. (Note: this page's variant changed between loads on 28 Nov 2026 — an earlier load instead asked for the first-appearance position of each distinct value, and one of that version's samples contradicted its own rule. The version archived here is the stable one seen on repeat loads.)

## Input

Line 1: n, the number of elements. Line 2: n space-separated integers.

## Output

Print the distinct integers in order of first appearance, separated by a single space.

## Constraints

- 1 ≤ n ≤ 100
- 0 ≤ value ≤ 100

## Samples

### Sample 1

Input:
```
7
12 5 12 99 5 0 12
```

Output:
```
12 5 99 0
```

### Sample 2

Input:
```
4
7 7 7 7
```

Output:
```
7
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
