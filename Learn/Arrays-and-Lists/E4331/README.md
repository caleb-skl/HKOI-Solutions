# E4331 — Remove All Target Values

Source: https://judge.hkoi.org/task/E4331 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a sequence of N integers and a target T, remove all elements equal to T, preserving the relative order of the remaining elements. Output the number of remaining elements, then the remaining sequence.

## Input

Line 1: N. Line 2: N space-separated integers A1..AN. Line 3: the target T.

## Output

Line 1: the number of remaining elements. If at least one remains, line 2: the remaining elements separated by single spaces. If none remain, output only the first line (0).

## Constraints

- 1 ≤ N ≤ 100
- -1,000,000 ≤ each Ai ≤ 1,000,000
- -1,000,000 ≤ T ≤ 1,000,000

## Samples

### Sample 1

Input:
```
8
3 1 3 2 3 4 3 5
3
```

Output:
```
4
1 2 4 5
```

### Sample 2

Input:
```
5
4 1 7 2 9
6
```

Output:
```
5
4 1 7 2 9
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
