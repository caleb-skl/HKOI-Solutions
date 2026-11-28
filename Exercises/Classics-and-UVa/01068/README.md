# 01068 — Moliu Sorting I

Source: https://judge.hkoi.org/task/01068 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given N pairs of numbers. The moliu index of a pair (X, Y) is defined as X^2 + Y^2. Write a program to sort these pairs in ascending order of moliu index.

## Input

The first line of the input contains a positive integer N (1 ≤ N ≤ 100), the number of pairs. Each of the next N lines contains two integers X and Y (−32768 ≤ X, Y ≤ 32767).

## Output

Output N lines, each of which contains two integers X and Y separated by a single space. The pairs should be output in ascending order of moliu index. You may assume that all the moliu indices of the given pairs are distinct.

## Samples

Sample 1 input:
```
3
3 3
1 1
2 2
```
Sample 1 output:
```
1 1
2 2
3 3
```

## Constraints

1 ≤ N ≤ 100; −32768 ≤ X, Y ≤ 32767.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
