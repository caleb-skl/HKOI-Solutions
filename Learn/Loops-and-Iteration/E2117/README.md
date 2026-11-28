# E2117 — Output Clap for Multiples

Source: https://judge.hkoi.org/task/E2117 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Read two integers N and K. For each integer x from 1 through N in increasing order, output `Clap` if x is divisible by K, otherwise output x. Each result goes on a separate line.

## Input

The input contains two integers N and K, separated by a space.

## Output

Exactly N lines: `Clap` if x is divisible by K, otherwise x.

## Constraints

- 1 ≤ N ≤ 100
- 1 ≤ K ≤ 100

## Samples

### Sample 1

Input:
```
10 3
```

Output:
```
1
2
Clap
4
5
Clap
7
8
Clap
10
```

### Sample 2

Input:
```
5 7
```

Output:
```
1
2
3
4
5
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
