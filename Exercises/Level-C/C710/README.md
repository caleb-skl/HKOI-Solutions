# C710 — Counting sort

Source: https://judge.hkoi.org/task/C710 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given an array a of size N with values from 1 to 100, output the number of occurrences of each number from 1 to 100, followed by the sorted array (counting sort).

## Input

The first line contains a single integer N. The second line contains N integers a_i.

## Output

The first line of the output contains 100 integers, where the i-th integer is the number of occurrences of i in the array. The second line contains N integers: the sorted array in non-decreasing order.

## Samples

Sample 1 input:
```
8
1 7 5 4 4 2 3 6
```
Sample 1 output:
```
1 1 1 2 1 1 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1 2 3 4 4 5 6 7
```

Sample 2 input:
```
1
10
```
Sample 2 output:
```
0 0 0 0 0 0 0 0 0 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
10
```

## Constraints

Subtasks: (30 points) 1 ≤ N ≤ 10^5, 1 ≤ a_i ≤ 100; (70 points) no additional constraints. The description mentions N up to 10^7 while the Input section says N ≤ 10^5 (see Notes).

## Notes

The page abbreviates the sample's first output line with "(... followed by 90 zeroes)"; the full 100 counts are reproduced in the Samples above. The description says N can be up to 10^7, but the Input section and subtask 1 both give N ≤ 10^5.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
