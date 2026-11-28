# 01049 — Chocolate

Source: https://judge.hkoi.org/task/01049 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

One day, a chocolate bar was cut into N pieces. Chocolate bars are usually rectangular in shape, so we may assume that all the pieces have the same width. The pieces may have different lengths. Unfortunately, you do not know the length of the original chocolate bar, and all you know are the lengths of the pieces. Please write a program to find the minimum possible length of the original chocolate bar.

## Input

The first line of the input contains an integer N (1 ≤ N ≤ 64). The second line contains N positive integers (< 50), each representing the length of a piece.

## Output

Output an integer, the minimum possible length of the original chocolate bar.

## Samples

Sample 1 input:
```
7
4 3 3 3 2 2 1
```
Sample 1 output:
```
6
```

## Constraints

1 ≤ N ≤ 64; each piece length is a positive integer less than 50.

## Notes

The pieces must reassemble exactly into bars of the original length L, so L is at least the longest piece, L divides the total length, and the pieces can be partitioned into groups each summing to exactly L; the task is to find the smallest such L. In the sample the pieces sum to 18 and group as 4+2, 3+3, 3+2+1, each totalling 6. The archived program tries the divisors of the total in increasing order and tests each with an exact partition search.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
