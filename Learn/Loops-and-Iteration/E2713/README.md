# E2713 — Sum Squares with Digit-Sum Skips

Source: https://judge.hkoi.org/task/E2713 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the supplied program: for each value from 1 through N it computes the digit sum; the missing piece is the `if` that `continue`s (skips the value) when the digit sum equals K. All other values have their squares added to the total, which is printed at the end.

## Input

One line with two integers N and K.

## Output

Output the sum of x² over all x from 1 to N whose digit sum is not K.

## Constraints

- 1 ≤ N ≤ 10000
- 1 ≤ K ≤ 36

## Samples

### Sample 1

Input:
```
30 3
```

Output:
```
7961
```

### Sample 2

Input:
```
100 1
```

Output:
```
328249
```

> **Note:** The judge page's sample values appear to vary between visits; the archived solution follows the stated rule, which the shown samples satisfy.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
