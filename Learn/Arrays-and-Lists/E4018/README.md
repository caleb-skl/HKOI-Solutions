# E4018 — Reverse Traversal

Source: https://judge.hkoi.org/task/E4018 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

DEBUG task: repair the reverse traversal loop in the supplied program so it outputs all N stored elements from the final element to the first, one per line. The fault is the loop condition `while index > 0`, which never visits index 0; the fix inside the DEBUG region is `while index >= 0`.

## Input

Line 1: N. Line 2: N space-separated integers.

## Output

Output the N stored integers in reverse order, one per line.

## Constraints

- 1 ≤ N ≤ 100
- Each integer is between -1,000,000 and 1,000,000

## Samples

### Sample 1

Input:
```
5
7 -3 12 0 9
```

Output:
```
9
0
12
-3
7
```

### Sample 2

Input:
```
1
42
```

Output:
```
42
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
