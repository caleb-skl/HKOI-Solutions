# E1813 — Floor and Ceiling

Source: https://judge.hkoi.org/task/E1813 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Read a positive decimal number X that is not an integer. Output its floor (the greatest integer ≤ X) and its ceiling (the least integer ≥ X) on separate lines, as whole numbers with no decimal points.

## Input

The input contains one positive decimal number X on one line.

## Output

Output two whole-number results on separate lines: the floor of X, then the ceiling of X.

## Constraints

- 0.0 < X < 1,000,000.0
- X has at most 3 digits after the decimal point
- X is not a whole number

## Samples

### Sample 1

Input:
```
3.7
```

Output:
```
3
4
```

### Sample 2

Input:
```
0.2
```

Output:
```
0
1
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
