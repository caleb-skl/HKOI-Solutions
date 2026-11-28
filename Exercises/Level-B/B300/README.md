# B300 — Recurrence

Source: https://judge.hkoi.org/task/B300 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given the recurrence F_1 = F_2 = F_3 = 1 and F_n = a × F_{n−1} + b × F_{n−2} + c × F_{n−3} for n > 3, calculate F_N mod (10^9 + 7).

## Input

The first line contains four integers N, a, b and c.

## Output

Output one line containing F_N mod (10^9 + 7).

## Samples

Sample 1 input:
```
6 2 3 4
```
Sample 1 output:
```
81
```

Sample 2 input:
```
100000 3 7 9
```
Sample 2 output:
```
908250026
```

## Constraints

1 ≤ N, a, b, c ≤ 10^5.

## Notes

Since N ≤ 10^5, a direct O(N) iteration with a rolling window of three values is fast enough; no matrix exponentiation is needed.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
