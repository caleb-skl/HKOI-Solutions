# E2331 — Initialize the Minimum Correctly

Source: https://judge.hkoi.org/task/E2331 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

DEBUG task: the supplied program should output the smallest of N values, but it initialises `minimum = 0` in the marked region. Fix the marked region so it reads the first input value and initialises `minimum` with it; the existing loop then reads the remaining N − 1 values.

## Input

The first line contains an integer N. The next N lines each contain one integer.

## Output

Output the smallest value among the N integers.

## Constraints

- 1 ≤ N ≤ 100
- Each value is between -10^9 and 10^9 inclusive

## Samples

### Sample 1

Input:
```
5
100
20
35
10
60
```

Output:
```
10
```

### Sample 2

Input:
```
4
-5
-12
-3
-9
```

Output:
```
-12
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
