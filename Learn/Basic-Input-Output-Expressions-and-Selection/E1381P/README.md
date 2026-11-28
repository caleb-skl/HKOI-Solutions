# E1381P — Combine Boolean Conditions (Python)

Source: https://judge.hkoi.org/task/E1381P · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Write a complete Python program that reads three integers A, B and C (each 1 for true, 0 for false) and outputs True if (A and B) or (not C) is true, False otherwise.

## Input

The input consists of three lines containing integers A, B and C, each 0 or 1.

## Output

Output exactly one of True or False on one line.

## Constraints

- Each of A, B, C is 0 or 1

## Samples

### Sample 1

Input:
```
1
0
1
```

Output:
```
True (as shown on the judge; see note)
```

### Sample 2

Input:
```
0
1
0
```

Output:
```
True
```

### Sample 3

Input:
```
0
0
1
```

Output:
```
False
```

> **Note:** On the judge page, Sample 1 (input 1, 0, 1) is shown with output True, but the stated rule gives (1 and 0) or (not 1) = False. The sample appears inconsistent on the judge itself; the archived answer follows the stated rule.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
