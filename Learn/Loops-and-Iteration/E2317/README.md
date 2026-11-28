# E2317 — Are All Marks Valid?

Source: https://judge.hkoi.org/task/E2317 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a series of exam marks, determine whether all of them are valid. A mark is valid if it is between 0 and 100 inclusive. Output `All valid` if so, otherwise `Invalid` (case-sensitive).

## Input

The first line contains an integer N. The next N lines each contain one integer.

## Output

Output `All valid` if every mark is between 0 and 100 inclusive, otherwise `Invalid`.

## Constraints

- 1 ≤ N ≤ 100
- Each value is between -10^9 and 10^9 inclusive

## Samples

### Sample 1

Input:
```
4
55
100
0
82
```

Output:
```
All valid
```

### Sample 2

Input:
```
3
70
-5
90
```

Output:
```
Invalid
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
