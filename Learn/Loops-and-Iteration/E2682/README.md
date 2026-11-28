# E2682 — Factor Pairs up to the Square Root

Source: https://judge.hkoi.org/task/E2682 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a positive integer N, find all pairs of factors (a, b) with a × b = N and a ≤ b. Print each pair as `a b` on its own line, in ascending order of a. Only values of a up to the square root of N need checking.

## Input

The input consists of a single positive integer N.

## Output

Print each factor pair as `a b`, in ascending order of a.

## Constraints

- 1 ≤ N ≤ 1,000,000

## Samples

### Sample 1

Input:
```
36
```

Output:
```
1 36
2 18
3 12
4 9
6 6
```

### Sample 2

Input:
```
12
```

Output:
```
1 12
2 6
3 4
```

> **Note:** The judge page's sample values appear to vary between visits; the archived solution follows the stated rule, which the shown samples satisfy.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
