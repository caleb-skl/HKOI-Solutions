# C202 — Difference Array

Source: https://judge.hkoi.org/task/C202 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given an array A of length N, all elements initially 0, process Q operations. Each operation is of the form (Di, Li, Ri): add Di to all elements of A from the Li-th to the Ri-th inclusive. Output the final array A.

## Input

The first line contains two integers N and Q. Each of the next Q lines contains three integers Di, Li and Ri.

## Output

Output N lines. The i-th line contains a single integer, Ai, the i-th element of the final array.

## Samples

Sample 1 input:
```
5 3
5 1 5
-2 2 3
8 4 4
```
Sample 1 output:
```
5
3
3
13
5
```

Sample 2 input:
```
1 1
8 1 1
```
Sample 2 output:
```
8
```

Sample 3 input:
```
9 2
2 3 8
-4 2 5
```
Sample 3 output:
```
0
-4
-2
-2
-2
2
2
2
0
```

## Constraints

1 ≤ N, Q ≤ 2 × 10^5; -1000 ≤ Di ≤ 1000; 1 ≤ Li ≤ Ri ≤ N.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
