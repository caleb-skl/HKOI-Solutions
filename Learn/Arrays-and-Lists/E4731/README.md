# E4731 — Alternate Two Sequences

Source: https://judge.hkoi.org/task/E4731 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are given two sequences A and B, each of length N. Print their elements alternately, starting with A: for each i from 0 to N−1, print A[i] then B[i], each on its own line.

## Input

Line 1: N. Line 2: N integers, sequence A. Line 3: N integers, sequence B.

## Output

Output 2 × N lines: A[i] on line 2i+1 and B[i] on line 2i+2.

## Constraints

- 1 ≤ N ≤ 100
- -1,000 ≤ A[i], B[i] ≤ 1,000

## Samples

### Sample 1

Input:
```
3
1 3 5
2 4 6
```

Output:
```
1
2
3
4
5
6
```

### Sample 2

Input:
```
2
10 20
30 40
```

Output:
```
10
30
20
40
```

### Sample 3

Input:
```
1
7
8
```

Output:
```
7
8
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
