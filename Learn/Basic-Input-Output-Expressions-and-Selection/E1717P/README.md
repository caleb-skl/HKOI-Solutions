# E1717P — Two Rules for Rounding .5 Values (Python)

Source: https://judge.hkoi.org/task/E1717P · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Write a complete Python program that reads one decimal number x and outputs two integers on separate lines: the result of rounding x to the nearest integer under Rule 1, then under Rule 2. Rule 1 (Round Rightward): halfway values round toward positive infinity. Rule 2 (Round Away from Zero): halfway values round away from zero. Otherwise both rules round to the nearest integer.

## Input

The input consists of a single line containing one decimal number x.

## Output

Output two integers on separate lines: the Rule 1 result, then the Rule 2 result.

## Constraints

- -100000.0 ≤ x ≤ 100000.0

## Samples

### Sample 1

Input:
```
8.5
```

Output:
```
9
9
```

### Sample 2

Input:
```
-8.5
```

Output:
```
-8
-9
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
