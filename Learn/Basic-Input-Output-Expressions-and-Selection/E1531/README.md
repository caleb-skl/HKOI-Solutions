# E1531 — Hundreds, Tens, and Units

Source: https://judge.hkoi.org/task/E1531 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Debugging task. The program below prints the hundreds, tens and units digits of a three-digit number, but exactly one line is wrong. Find the incorrect line and submit the corrected program:

```python
number = int(input())
# DEBUG BEGIN
hundreds = number // 100
remaining = number % 100
tens = remaining // 10
remaining = remaining // 10   # wrong line
units = remaining % 10
# DEBUG END
print(hundreds, tens, units)
```

## Input

The input consists of a single line containing one integer `N`.

## Output

Output three integers separated by a space: the hundreds, tens and units digits of `N`.

## Constraints

- 100 ≤ N ≤ 999

## Samples

### Sample 1

Input:
```
437
```

Output:
```
4 3 7
```

> **Note:** The wrong line is `remaining = remaining // 10` before computing units: after taking the tens digit, `remaining` must stay as the last two digits so that `remaining % 10` gives the units digit. solution.py is the corrected program.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
