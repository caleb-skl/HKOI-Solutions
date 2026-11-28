# E4211 — First Matching Position

Source: https://judge.hkoi.org/task/E4211 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a sequence of N integers and a target T, find the first position (smallest 1-based index) where the element equals T. If no element equals T, output −1.

## Input

Line 1: N. Line 2: N space-separated integers A1..AN. Line 3: the target T.

## Output

Output the 1-based position of the first occurrence of T, or −1 if it does not appear.

## Constraints

- 1 ≤ N ≤ 100
- -1,000,000 ≤ each Ai ≤ 1,000,000
- -1,000,000 ≤ T ≤ 1,000,000

## Samples

### Sample 1

Input:
```
6
4 7 2 7 9 7
7
```

Output:
```
2
```

### Sample 2

Input:
```
4
1 3 5 9
2
```

Output:
```
-1
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
