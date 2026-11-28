# E4113 — Multiple Position Queries

Source: https://judge.hkoi.org/task/E4113 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a sequence of N integers and Q queries, each giving a 1-based position P, output the element stored at position P for each query.

## Input

Line 1: N. Line 2: N space-separated integers A1..AN. Line 3: Q, the number of queries. Then Q lines, each with one 1-based position P.

## Output

For each query, output the element at position P on its own line.

## Constraints

- 1 ≤ N ≤ 100
- -1,000,000 ≤ each Ai ≤ 1,000,000
- 1 ≤ Q ≤ 100
- 1 ≤ P ≤ N for each query

## Samples

### Sample 1

Input:
```
5
10 20 30 40 50
3
4
1
5
```

Output:
```
40
10
50
```

### Sample 2

Input:
```
1
99
2
1
1
```

Output:
```
99
99
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
