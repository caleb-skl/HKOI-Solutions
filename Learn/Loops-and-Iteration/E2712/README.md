# E2712 — First Value with Digit Sum K

Source: https://judge.hkoi.org/task/E2712 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the supplied program: for each value from A through B it computes the digit sum; the missing piece is the `if` that prints the value and breaks when the digit sum equals K. A matching value is guaranteed to exist.

## Input

One line with three integers A, B and K.

## Output

Output the first integer in [A, B] whose digit sum is K.

## Constraints

- 1 ≤ A ≤ B ≤ 10000
- 1 ≤ K ≤ 36

## Samples

### Sample 1

Input:
```
10 30 5
```

Output:
```
14
```

### Sample 2

Input:
```
100 110 1
```

Output:
```
100
```

> **Note:** The judge page's sample values appear to vary between visits; the archived solution follows the stated rule, which the shown samples satisfy.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
