# 01090 — Diligent

Source: https://judge.hkoi.org/task/01090 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You have a set S, which is initially empty. You need to process N queries. In each query, you will be given an integer a_i. If a_i is not in S, add a_i into S, and print "in". Otherwise, remove a_i from S, and print "out".

## Input

The first line of the input is N, the number of queries. Each of the following N lines contains an integer a_i.

## Output

For each query, output "in" or "out" on a separate line.

## Samples

Sample 1 input:
```
5
1
3
1
3
1
```
Sample 1 output:
```
in
in
out
out
in
```

## Constraints

1 ≤ N ≤ 5 × 10^5; 0 ≤ a_i ≤ 2147483647.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
