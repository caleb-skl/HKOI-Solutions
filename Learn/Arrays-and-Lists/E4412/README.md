# E4412 — Digit Frequencies

Source: https://judge.hkoi.org/task/E4412 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are given a list of single-digit numbers. Count how many times each digit 0 through 9 appears in the list. (The program shown on the page is the complete answer and is archived as-is.)

## Input

Line 1: n, the number of elements. Line 2: n space-separated integers.

## Output

Print 10 space-separated integers: the frequency of 0, then 1, and so on up to 9.

## Constraints

- 1 ≤ n ≤ 100
- Each number is a digit from 0 to 9

## Samples

### Sample 1

Input:
```
8
3 0 9 3 2 0 3 7
```

Output:
```
2 0 1 3 0 0 0 1 0 1
```

### Sample 2

Input:
```
1
5
```

Output:
```
0 0 0 0 0 1 0 0 0 0
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
