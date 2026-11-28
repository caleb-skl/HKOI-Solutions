# E2132 — Clap Rule

Source: https://judge.hkoi.org/task/E2132 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Read an integer K. For each integer x from 1 through 20 in increasing order, output `Clap` if x is divisible by K or the decimal representation of x contains the digit K; otherwise output x. Each result goes on a separate line (if both conditions hold, output `Clap` only once).

## Input

The input contains one integer K.

## Output

Exactly 20 lines: `Clap` if x is divisible by K or contains the digit K, otherwise x.

## Constraints

- 2 ≤ K ≤ 9

## Samples

### Sample 1

Input:
```
3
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
11
Clap
Clap
14
Clap
16
17
Clap
19
20
```

### Sample 2

Input:
```
7
```

Output:
```
1
2
3
4
5
6
Clap
8
9
10
11
12
13
Clap
15
16
Clap
18
19
20
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
