# E4532 — Adult Fare Matrix Lookup

Source: https://judge.hkoi.org/task/E4532 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A railway charges an adult fare between any two different stations, numbered 1 to N; because travel costs the same in both directions, the fare between From and To is stored at row min(From, To), column max(From, To) (1-based) of the N × N fare matrix. Given N, the matrix and two different station numbers From and To, output that fare with exactly 1 digit after the decimal point.

## Input

Line 1: N, the number of stations. Then N lines, each with N space-separated decimal numbers (the fare matrix). Last line: two different 1-based station numbers From and To.

## Output

Output the fare at row min(From, To), column max(From, To), with exactly 1 digit after the decimal point.

## Constraints

- 2 ≤ N ≤ 20
- 1 ≤ From, To ≤ N and From ≠ To
- Each fare is a non-negative decimal from 0.0 to 1000.0 with exactly 1 digit after the decimal point

## Samples

### Sample 1

Input:
```
3
0.0 12.5 20.0
98.1 0.0 7.5
88.8 77.7 0.0
3 1
```

Output:
```
20.0
```

### Sample 2

Input:
```
2
0.0 4.0
91.2 0.0
1 2
```

Output:
```
4.0
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
