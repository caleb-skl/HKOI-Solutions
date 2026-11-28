# D206 — 3n+1 problem

Source: https://judge.hkoi.org/task/D206 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given an integer N, generate the 3n+1 sequence: start with N; if the current number is even, divide it by 2; if it is odd, multiply it by 3 and add 1; repeat until the number becomes 1. Output the whole sequence. (Earlier loads on 28 Nov 2026 showed sample data inconsistent with this rule; the samples archived here are the stable ones.)

## Input

A single integer N.

## Output

Output the sequence, with each number on a separate line.

## Constraints

- 1 ≤ N ≤ 9999

## Samples

### Sample 1

Input:
```
13
```

Output:
```
13
40
20
10
5
16
8
4
2
1
```

### Sample 2

Input:
```
6
```

Output:
```
6
3
10
5
16
8
4
2
1
```

### Sample 3

Input:
```
1
```

Output:
```
1
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
