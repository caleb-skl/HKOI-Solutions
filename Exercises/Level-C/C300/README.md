# C300 — Gift Distribution I

Source: https://judge.hkoi.org/task/C300 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Bob is giving candies to his N friends. He has M candies in total. He wants to gift ALL of the candies to his friends, with each friend receiving at least 1 candy. Help Bob distribute the candies. If there are multiple ways, output any of them. If it is impossible, output -1. (Constructive problem: any valid distribution is accepted.)

## Input

The first and only line contains two integers N and M.

## Output

If it is impossible, output -1. Otherwise, output N positive integers on one line: the amount of candies each friend receives.

## Samples

Sample 1 input:
```
5 10
```
Sample 1 output:
```
2 2 2 2 2
```

Sample 2 input:
```
5 3
```
Sample 2 output:
```
-1
```

## Constraints

1 ≤ N ≤ 10^5, 0 ≤ M ≤ 10^9.

## Notes

Possible exactly when M ≥ N: give everyone 1 candy and all the remaining M − N candies to the first friend. (The page shows two different valid outputs for the input `5 10`; any valid distribution is accepted.)

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
