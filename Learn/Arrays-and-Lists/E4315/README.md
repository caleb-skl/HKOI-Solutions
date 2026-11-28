# E4315 — Reverse a Segment

Source: https://judge.hkoi.org/task/E4315 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a sequence of N integers and endpoints L and R (1-based, inclusive), reverse the order of the elements in the segment from position L to position R, leaving all other elements unchanged, and output the resulting sequence.

## Input

Line 1: N. Line 2: N space-separated integers A1..AN. Line 3: two integers L and R (1 ≤ L ≤ R ≤ N).

## Output

Output the resulting sequence on a single line, with elements separated by single spaces.

## Constraints

- 1 ≤ N ≤ 100
- -1,000,000 ≤ each Ai ≤ 1,000,000
- 1 ≤ L ≤ R ≤ N

## Samples

### Sample 1

Input:
```
5
1 2 3 4 5
2 4
```

Output:
```
1 4 3 2 5
```

### Sample 2

Input:
```
4
9 8 7 6
1 3
```

Output:
```
7 8 9 6
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
