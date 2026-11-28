# E2333 — Running Maximum Minus Minimum

Source: https://judge.hkoi.org/task/E2333 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a series of integers, after reading each value output the difference between the maximum and minimum values seen so far, one per line.

## Input

The first line contains an integer N. The next N lines each contain one integer.

## Output

After each value, output (maximum so far) − (minimum so far), one per line.

## Constraints

- 1 ≤ N ≤ 100
- Each value is between -10^9 and 10^9 inclusive

## Samples

### Sample 1

Input:
```
5
3
1
4
1
5
```

Output:
```
0
2
3
3
4
```

### Sample 2

Input:
```
3
-2
-5
-1
```

Output:
```
0
3
4
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
