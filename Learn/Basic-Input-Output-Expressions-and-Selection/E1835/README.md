# E1835 — Evaluate a Quadratic Formula Value

Source: https://judge.hkoi.org/task/E1835 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Read the integers A, B and D. Calculate X = (−B + √D) / (2A) using the quadratic formula. D is already supplied, is non-negative and is guaranteed to be a perfect square. Do not calculate the discriminant or the other root. Output X with exactly 3 digits after the decimal point.

## Input

The input contains three integers on a single line: A, B and D.

## Output

Output X formatted with exactly 3 digits after the decimal point.

## Constraints

- -10,000 ≤ A, B ≤ 10,000
- A ≠ 0
- 0 ≤ D ≤ 1,000,000, a perfect square

## Samples

### Sample 1

Input:
```
1 -5 1
```

Output:
```
3.000
```

### Sample 2

Input:
```
2 3 25
```

Output:
```
0.500
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
