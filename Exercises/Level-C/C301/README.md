# C301 — Secret Array I

Source: https://judge.hkoi.org/task/C301 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Construct a permutation A of length N with exactly K fixed points. X is a fixed point of A if A_X = X. Output any such permutation, or -1 if it is impossible.

## Input

The first and only line contains two integers N and K.

## Output

If it is impossible, output -1. Otherwise, output N integers on one line: the permutation.

## Samples

Sample 1 input:
```
5 3
```
Sample 1 output:
```
1 4 3 2 5
```

Sample 2 input:
```
3 2
```
Sample 2 output:
```
-1
```

## Constraints

1 ≤ N ≤ 10^5, 0 ≤ K ≤ N.

## Notes

Impossible exactly when K = N − 1: if N − 1 points are fixed, the last element is forced to be fixed too. Otherwise keep the first K points fixed and cyclically shift the remaining N − K ≥ 2 values by one position, which creates no new fixed point.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
