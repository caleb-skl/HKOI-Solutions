# E3835 — Compact Comparison

Source: https://judge.hkoi.org/task/E3835 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the supplied program: evaluate a compact comparison expression containing two decimal integers A and B (each optionally preceded by '-'), exactly one operator from <, = and >, and no spaces. Find the operator, convert the text on its left and right to integers, and determine whether the comparison is true. Output exactly True or False. (In the input, '=' means equality; it is not written as '=='.)

## Input

One line: a compact comparison expression with no spaces, of the form [optional minus]digits[operator][optional minus]digits.

## Output

Output exactly `True` if the comparison is correct, `False` otherwise.

## Constraints

- -1,000,000 ≤ A, B ≤ 1,000,000
- Each operand has at least one digit
- Exactly one operator; no spaces

## Samples

### Sample 1

Input:
```
-12<345
```

Output:
```
True
```

### Sample 2

Input:
```
4>17
```

Output:
```
False
```

### Sample 3

Input:
```
-6>-40
```

Output:
```
True
```

### Sample 4

Input:
```
-19<0
```

Output:
```
True
```

### Sample 5

Input:
```
32>45
```

Output:
```
False
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
