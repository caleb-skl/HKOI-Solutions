# 20108 — Maximum Sum

Source: https://judge.hkoi.org/task/20108 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a set of n integers, one is to find the maximum value of a sum of a sub-series of them. A sub-series is a sequence of consecutive elements of the original sequence. Our task is to find the maximum sum of a sub-series. If all integers are negative, then the maximum sum is the maximum of them (the largest one, the one which is closest to zero). If all integers are positive, then the maximum sum is the sum of all of them.

## Input

The first line of the input contains a single integer N. The next line contains N integers separated by spaces.

## Output

The output contains a single integer, which is the maximum sum.

## Samples

Sample 1 input:
```
6
9 2 -4 1 -1 8
```
Sample 1 output:
```
15
```

## Constraints

N ≤ 100, −127 ≤ A[i] ≤ 127.

## Notes

The sub-series must be non-empty (when all integers are negative the answer is the largest single element). The archived program is Kadane's algorithm. Footer on the page: "Copyright ACM. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
