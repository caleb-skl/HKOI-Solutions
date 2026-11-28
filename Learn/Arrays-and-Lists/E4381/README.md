# E4381 — Rotate Left by K Positions

Source: https://judge.hkoi.org/task/E4381 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a sequence of N integers and K, rotate the sequence left by K positions: the first K elements move to the end in the same order, and the remaining elements move to the front, preserving order. Output the resulting sequence.

## Input

Line 1: N. Line 2: N space-separated integers A1..AN. Line 3: K, the number of positions to rotate.

## Output

Output the resulting sequence on a single line, with elements separated by single spaces.

## Constraints

- 1 ≤ N ≤ 100
- -1,000,000 ≤ each Ai ≤ 1,000,000
- 0 ≤ K < N

## Samples

### Sample 1

Input:
```
5
1 2 3 4 5
2
```

Output:
```
3 4 5 1 2
```

### Sample 2

Input:
```
4
7 8 9 10
0
```

Output:
```
7 8 9 10
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
