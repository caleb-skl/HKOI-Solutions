# E2931 — Longest Increasing Run

Source: https://judge.hkoi.org/task/E2931 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a sequence of N integers, a run is a maximal contiguous segment where each element is strictly greater than the previous one. Find the length of the longest increasing run.

## Input

Two lines: N, then N integers separated by spaces.

## Output

Output the length of the longest increasing run.

## Constraints

- 1 ≤ N ≤ 10^5
- -10^9 ≤ each value ≤ 10^9

## Samples

### Sample 1

Input:
```
8
2 4 7 3 5 6 8 1
```

Output:
```
4
```

### Sample 2

Input:
```
5
5 4 3 2 1
```

Output:
```
1
```

### Sample 3

Input:
```
5
1 2 3 4 5
```

Output:
```
5
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
