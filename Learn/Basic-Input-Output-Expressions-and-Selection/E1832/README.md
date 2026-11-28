# E1832 — Number of Real Roots

Source: https://judge.hkoi.org/task/E1832 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

For a quadratic equation Ax² + Bx + C = 0 (A ≠ 0), read integers A, B and C and calculate the discriminant D = B² − 4AC. Output the number of real roots: 2 when D is positive, 1 when D is zero, 0 when D is negative. Do not calculate the roots themselves.

## Input

The input contains three integers on a single line: A, B and C.

## Output

Output one integer (0, 1 or 2).

## Constraints

- -10,000 ≤ A, B, C ≤ 10,000
- A ≠ 0

## Samples

### Sample 1

Input:
```
1 -5 6
```

Output:
```
2
```

### Sample 2

Input:
```
1 2 1
```

Output:
```
1
```

### Sample 3

Input:
```
1 0 4
```

Output:
```
0
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
