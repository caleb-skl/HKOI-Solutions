# C203 — Discretization

Source: https://judge.hkoi.org/task/C203 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given an array A of N integers, the rank of an integer X (in A) is defined as 1 plus the number of distinct integers in A strictly smaller than X. You are given Q queries, each asking for the rank of an integer Xi (in A). Write a program to find the ranks of the Q integers.

## Input

The first line contains two integers N and Q. The second line contains N integers A1, ..., AN. Each of the following Q lines contains a single integer Xi. Xi is guaranteed to be an integer in A.

## Output

For each query, output a single integer on a new line: the rank of Xi.

## Samples

Sample 1 input:
```
6 3
10 20 30 10 40 30
20
40
30
```
Sample 1 output:
```
2
4
3
```

Sample 2 input:
```
6 5
5 3 1 2 3 4
3
4
1
2
5
```
Sample 2 output:
```
3
4
1
2
5
```

Sample 3 input:
```
3 1
8 8 8
8
```
Sample 3 output:
```
1
```

## Constraints

1 ≤ N, Q ≤ 10^5; 0 ≤ Ai ≤ 10^9; 0 ≤ Xi ≤ 10^9.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
