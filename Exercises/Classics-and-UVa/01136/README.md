# 01136 — Advertisement

Source: https://judge.hkoi.org/task/01136 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

An advertisement agency would like to advertise on the roadside. There are N intervals [S_i, F_i] on the road. For each interval, at least one advertisement should be put on the roadside at a position within the interval. Your task is to determine the minimum number of advertisements to satisfy all intervals.

## Input

The first line contains a positive integer N. Each of the following N lines contains two integers S_i, F_i, where S_i and F_i denote the starting and finishing positions of interval i respectively. Note that S_i ≤ F_i.

## Output

Output a single integer, the minimum number of advertisements.

## Samples

Sample 1 input:
```
5
2 5
4 8
5 9
10 15
13 16
```
Sample 1 output:
```
2
```

## Constraints

1 ≤ N ≤ 100000; 1 ≤ S_i ≤ F_i ≤ 10^9.

## Subtasks

- Subtask 1 (20 points): N ≤ 10
- Subtask 2 (30 points): N ≤ 1000
- Subtask 3 (50 points): N ≤ 100000

## Notes

The classic greedy is optimal: sort the intervals by finishing position, place an advertisement at the finish of the first uncovered interval, and repeat. In the sample, advertisements at positions 5 and 14 cover all five intervals.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
