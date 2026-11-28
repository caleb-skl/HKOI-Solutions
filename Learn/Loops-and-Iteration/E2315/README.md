# E2315 — Was There a Zero?

Source: https://judge.hkoi.org/task/E2315 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the two marked regions of the supplied program: initialise the Boolean `has_zero` before the loop, and update it inside the loop when a value is zero. The program outputs `Yes` if at least one of the N integers is zero, otherwise `No` (case-sensitive).

## Input

The first line contains an integer N. The next N lines each contain one integer.

## Output

Output `Yes` if at least one integer is zero, otherwise `No`.

## Constraints

- 1 ≤ N ≤ 100
- Each value is between -10^9 and 10^9 inclusive

## Samples

### Sample 1

Input:
```
4
7
-3
0
12
```

Output:
```
Yes
```

### Sample 2

Input:
```
3
5
-1
9
```

Output:
```
No
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
