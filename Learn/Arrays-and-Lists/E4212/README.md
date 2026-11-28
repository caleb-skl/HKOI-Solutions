# E4212 — Replace Every Match

Source: https://judge.hkoi.org/task/E4212 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a sequence of N integers and two integers T and X, replace every element equal to T with X, leaving all other elements unchanged, and output the resulting sequence.

## Input

Line 1: N. Line 2: N space-separated integers A1..AN. Line 3: two integers T and X.

## Output

Output the resulting sequence on a single line, separated by single spaces.

## Constraints

- 1 ≤ N ≤ 100
- -1,000,000 ≤ each Ai ≤ 1,000,000
- -1,000,000 ≤ T, X ≤ 1,000,000

## Samples

### Sample 1

Input:
```
5
4 7 9 7 1
7 0
```

Output:
```
4 0 9 0 1
```

### Sample 2

Input:
```
4
3 1 4 1
6 9
```

Output:
```
3 1 4 1
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
