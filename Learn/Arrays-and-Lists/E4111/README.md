# E4111 — Sum of a Segment

Source: https://judge.hkoi.org/task/E4111 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a sequence of N integers and two endpoints L and R (1-based, inclusive), calculate the sum of the elements from position L to position R: AL + … + AR.

## Input

Line 1: N. Line 2: N space-separated integers A1..AN. Line 3: two integers L and R (1 ≤ L ≤ R ≤ N).

## Output

Output the sum of the elements from position L to position R, inclusive.

## Constraints

- 1 ≤ N ≤ 100
- -1,000,000 ≤ each Ai ≤ 1,000,000
- 1 ≤ L ≤ R ≤ N

## Samples

### Sample 1

Input:
```
5
3 1 4 1 5
2 4
```

Output:
```
6
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
