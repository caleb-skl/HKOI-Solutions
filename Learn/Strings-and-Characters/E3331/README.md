# E3331 — Weighted Digit Sum

Source: https://judge.hkoi.org/task/E3331 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a string `digits` of exactly 5 digit characters, compute the weighted sum where the i-th digit (1-based) is multiplied by its position i: 1×d1 + 2×d2 + 3×d3 + 4×d4 + 5×d5 (e.g. "12345" → 55).

## Input

A single line containing a string of exactly 5 digit characters.

## Output

Output the weighted sum.

## Constraints

- Exactly 5 digit characters (0-9)

## Samples

### Sample 1

Input:
```
12345
```

Output:
```
55
```

### Sample 2

Input:
```
00000
```

Output:
```
0
```

### Sample 3

Input:
```
31415
```

Output:
```
46
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
