# E4311 — Swap Two Elements

Source: https://judge.hkoi.org/task/E4311 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a sequence of N integers and two 1-based positions P and Q, swap the elements at positions P and Q, leaving all other elements unchanged, and output the resulting sequence.

## Input

Line 1: N. Line 2: N space-separated integers A1..AN. Line 3: two integers P and Q, the 1-based positions to swap.

## Output

Output the resulting sequence on a single line, with elements separated by single spaces.

## Constraints

- 1 ≤ N ≤ 100
- -1,000,000 ≤ each Ai ≤ 1,000,000
- 1 ≤ P, Q ≤ N

## Samples

### Sample 1

Input:
```
5
10 20 30 40 50
2 4
```

Output:
```
10 40 30 20 50
```

### Sample 2

Input:
```
3
7 8 9
1 1
```

Output:
```
7 8 9
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
