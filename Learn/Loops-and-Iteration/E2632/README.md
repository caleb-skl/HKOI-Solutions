# E2632 — Repeatedly Divide by K

Source: https://judge.hkoi.org/task/E2632 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given two positive integers N and K, repeatedly divide N by K as long as it is divisible by K. Output the number of divisions performed and the remaining value of N, on one line separated by a space.

## Input

One line with two positive integers N and K separated by a space.

## Output

Two integers on one line: the number of times N was divided by K, then the remaining value.

## Constraints

- 1 ≤ N ≤ 1,000,000
- 2 ≤ K ≤ 10

## Samples

### Sample 1

Input:
```
40 2
```

Output:
```
3 5
```

### Sample 2

Input:
```
35 2
```

Output:
```
0 35
```

> **Note:** The judge page's sample values appear to vary between visits; the archived solution follows the stated rule, which the shown samples satisfy.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
