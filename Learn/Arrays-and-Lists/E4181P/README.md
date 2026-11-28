# E4181P — Prefix Totals for Segment Queries (Python)

Source: https://judge.hkoi.org/task/E4181P · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a sequence of N integers and Q segment queries (L, R, 1-based inclusive), answer each query's segment sum using prefix totals: prefix[0] = 0 and prefix[i] = A1 + … + Ai, so the sum from L to R is prefix[R] − prefix[L−1]. Complete only the TODO sections of the supplied program: fill prefix[1..N], then print prefix[r] − prefix[l−1] per query.

## Input

Line 1: two integers N and Q. Line 2: N space-separated integers. Then Q lines, each with L and R.

## Output

Output Q lines, each with the sum of the segment for the corresponding query.

## Constraints

- 1 ≤ N ≤ 100
- -1,000,000 ≤ each Ai ≤ 1,000,000
- 1 ≤ Q ≤ 100
- 1 ≤ L ≤ R ≤ N for each query

## Samples

### Sample 1

Input:
```
5 3
2 4 1 7 3
1 3
2 4
1 5
```

Output:
```
7
12
17
```

### Sample 2

Input:
```
3 2
-10 20 -5
2 2
1 3
```

Output:
```
20
5
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
