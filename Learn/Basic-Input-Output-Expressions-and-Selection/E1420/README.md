# E1420 — Boundary Conditions

Source: https://judge.hkoi.org/task/E1420 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Debugging task. The program that determines the greater of two numbers (same shape as E1419) is broken: one condition is written incorrectly, so it gives the wrong answer when either input is the boundary value 99. Find the incorrect condition and submit the corrected program. (As rendered on the judge, the faulty condition mishandles the case where a value equals 99; the corrected program below compares the two numbers directly so the boundary case works.)

## Input

The input consists of two lines, each containing one integer (number1, then number2).

## Output

Output the greater of the two numbers.

## Constraints

- 1 ≤ number1 ≤ 99
- 1 ≤ number2 ≤ 99

## Samples

### Sample 1

Input:
```
99
17
```

Output:
```
99
```

### Sample 2

Input:
```
17
99
```

Output:
```
99
```

> **Note:** Debugging task: the fault is in the comparison condition, which fails when an input equals the boundary value 99. solution.py is the corrected program.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
