# E1719 — Convert a Decimal to Tenths

Source: https://judge.hkoi.org/task/E1719 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Write a complete program that reads a decimal number x and outputs x rounded to one decimal place (tenths): if the digit after the tenths place is 5 or more, round the tenths digit up (0.05 rounds up).

## Input

The input consists of a single line containing one decimal number x with at most two digits after the decimal point.

## Output

Output the value rounded to one decimal place on a single line.

## Constraints

- -100000.0 ≤ x ≤ 100000.0
- x has at most two digits after the decimal point

## Samples

### Sample 1

Input:
```
2.34
```

Output:
```
2.3
```

### Sample 2

Input:
```
5.67
```

Output:
```
5.7
```

### Sample 3

Input:
```
-1.25
```

Output:
```
-1.3
```

> **Note:** The judge text says "outputs the tenths digit of x as an integer", but its samples show the whole number rounded to one decimal place (2.34 → 2.3, -1.25 → -1.3); the archived answer follows the samples.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
