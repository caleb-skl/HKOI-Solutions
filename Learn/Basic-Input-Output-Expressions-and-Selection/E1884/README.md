# E1884 — Height from an Angle

Source: https://judge.hkoi.org/task/E1884 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Read a positive integer L (the length) and an integer angle D in degrees. Convert the angle to radians using the named constant PI = 3.141592653589793, and calculate the signed height H = L × sin(D × π/180). Output H with exactly 3 digits after the decimal point. "Signed" means an angle whose sine is negative produces a negative answer.

## Input

The input contains two integers on a single line: L and D.

## Output

Output H formatted with exactly 3 digits after the decimal point.

## Constraints

- 1 ≤ L ≤ 1,000,000
- 0 ≤ D ≤ 359
- Use PI = 3.141592653589793
- Do not round intermediate values

## Samples

### Sample 1

Input:
```
100 30
```

Output:
```
50.000
```

### Sample 2

Input:
```
50 0
```

Output:
```
0.000
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
