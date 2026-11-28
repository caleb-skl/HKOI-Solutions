# E4112 — Segment Minimum and Maximum

Source: https://judge.hkoi.org/task/E4112 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a sequence of N integers and two endpoints L and R (1-based, inclusive), find the minimum and maximum values in the segment from position L to position R.

## Input

Line 1: N. Line 2: N space-separated integers A1..AN. Line 3: two integers L and R (1 ≤ L ≤ R ≤ N).

## Output

Output two integers on separate lines: the minimum in the segment, then the maximum.

## Constraints

- 1 ≤ N ≤ 100
- -1,000,000 ≤ each Ai ≤ 1,000,000
- 1 ≤ L ≤ R ≤ N

## Samples

### Sample 1

Input:
```
6
8 3 9 2 7 5
2 5
```

Output:
```
2
9
```

### Sample 2

Input:
```
4
12 -5 30 7
2 2
```

Output:
```
-5
-5
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
