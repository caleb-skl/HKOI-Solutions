# E1415P — Course Pass Check (Python)

Source: https://judge.hkoi.org/task/E1415P · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Write a complete Python program that reads two integers S and A and outputs whether a student passes a course. A student passes if the score S is at least 50 and the number of absences A is at most 5.

## Input

The input consists of two lines containing integers S and A.

## Output

Output exactly one of Pass or Fail on one line.

## Constraints

- -1,000,000 ≤ S, A ≤ 1,000,000

## Samples

### Sample 1

Input:
```
72
3
```

Output:
```
Pass
```

### Sample 2

Input:
```
72
8
```

Output:
```
Fail
```

### Sample 3

Input:
```
40
2
```

Output:
```
Fail
```

> **Note:** The judge's starter program prints a Boolean (True/False), but the output specification and samples require Pass/Fail; the archived answer follows the specification.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
