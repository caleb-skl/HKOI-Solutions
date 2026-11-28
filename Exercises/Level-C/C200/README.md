# C200 — Partial Sum

Source: https://judge.hkoi.org/task/C200 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a sequence of N numbers A = [A1, A2, ..., AN], and Q queries of the form (Li, Ri), find the sum of A from the Li-th to the Ri-th inclusive for each query. For example, if A = [3, 1, 4, 1, 5] and the query is (2, 4), the answer is 1 + 4 + 1 = 6.

## Input

The first line contains two integers N and Q. The second line contains N integers A1, ..., AN. Each of the next Q lines contains two integers Li and Ri.

## Output

For each query, output a single integer on a new line: the sum of A from Li to Ri inclusive.

## Samples

Sample 1 input:
```
5 3
3 1 4 1 5
1 5
2 3
3 5
```
Sample 1 output:
```
14
5
10
```

Sample 2 input:
```
1 1
8
1 1
```
Sample 2 output:
```
8
```

Sample 3 input:
```
9 5
3 1 4 1 5 9 2 6 5
1 9
2 7
3 6
5 5
8 9
```
Sample 3 output:
```
36
22
19
5
11
```

## Constraints

1 ≤ N ≤ 10^5, 1 ≤ Q ≤ 2 × 10^5; 0 ≤ Ai ≤ 1000; 1 ≤ Li ≤ Ri ≤ N.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
