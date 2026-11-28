# E4414 — Detect a Repeated Value

Source: https://judge.hkoi.org/task/E4414 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are given a list of n values, each between 0 and 99. Determine whether any value appears more than once: complete the TODO section of the supplied program by checking, for each value, whether it has been seen before (marking has_duplicate) and marking it as seen.

## Input

Line 1: n, the number of elements. Line 2: n space-separated integers.

## Output

Print "YES" if any value appears more than once; otherwise print "NO".

## Constraints

- 1 ≤ n ≤ 100
- Each value is between 0 and 99 inclusive

## Samples

### Sample 1

Input:
```
5
10 25 3 25 8
```

Output:
```
YES
```

### Sample 2

Input:
```
4
0 99 42 17
```

Output:
```
NO
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
