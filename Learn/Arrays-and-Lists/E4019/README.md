# E4019 — Nondecreasing Order

Source: https://judge.hkoi.org/task/E4019 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a sequence of N integers, determine whether it is in nondecreasing order: every element after the first is greater than or equal to the element immediately before it. For N = 1 the sequence is nondecreasing. Output YES or NO.

## Input

Line 1: N. Line 2: N space-separated integers.

## Output

Output YES if the sequence is in nondecreasing order, NO otherwise.

## Constraints

- 1 ≤ N ≤ 100
- Each integer is between -1,000,000 and 1,000,000

## Samples

### Sample 1

Input:
```
5
1 3 3 7 10
```

Output:
```
YES
```

### Sample 2

Input:
```
4
10 20 15 25
```

Output:
```
NO
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
