# E4313 — Insert One Element Manually

Source: https://judge.hkoi.org/task/E4313 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the supplied program: insert the value X at 1-based position P by shifting the existing values at that position and later one place right, then increase the logical length by one — without using a built-in insertion operation or creating another list. The starter appends a spare 0 slot; the TODO region shifts values[i] = values[i−1] from the end down to position p−1, stores x there, and increases n by 1.

## Input

Line 1: N. Line 2: N space-separated integers. Line 3: P, the 1-based insertion position. Line 4: X, the value to insert.

## Output

Output the resulting sequence on a single line, separated by single spaces.

## Constraints

- 1 ≤ N ≤ 100
- -1,000,000 ≤ each Ai ≤ 1,000,000
- 1 ≤ P ≤ N + 1
- -1,000,000 ≤ X ≤ 1,000,000

## Samples

### Sample 1

Input:
```
4
7 8 9 10
3
99
```

Output:
```
7 8 99 9 10
```

### Sample 2

Input:
```
3
1 2 3
1
5
```

Output:
```
5 1 2 3
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
