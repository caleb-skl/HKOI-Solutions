# B111 — Point Update, Range Query

Source: https://judge.hkoi.org/task/B111 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given an array of N integers, support Q operations: `1 l r` — print the sum of a_l, ..., a_r; `2 i x` — set a_i to x.

## Input

The first line contains two integers N and Q. The second line contains N integers a_1, ..., a_N. Each of the following Q lines contains one operation (1 ≤ l ≤ r ≤ N; 1 ≤ i ≤ N; 1 ≤ x ≤ 10^6).

## Output

For each type 1 operation, print the answer on a separate line.

## Samples

Sample 1 input:
```
5 5
1 2 3 4 5
1 1 5
2 3 10
1 1 5
2 5 1
1 4 5
```
Sample 1 output:
```
15
22
5
```

Sample 2 input:
```
5 7
24 8 8 13 16
1 2 5
1 3 5
1 3 4
1 1 3
2 4 13
2 2 18
1 2 5
```
Sample 2 output:
```
45
37
21
40
55
```

## Constraints

1 ≤ N ≤ 10^5; 1 ≤ Q ≤ 10^5; 1 ≤ a_i ≤ 10^6.

## Notes

A Fenwick (binary indexed) tree gives O(log N) point assignment (via the delta) and range sum.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
