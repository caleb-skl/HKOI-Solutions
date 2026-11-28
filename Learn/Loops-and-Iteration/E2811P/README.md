# E2811P — Preserve Old Values (Python)

Source: https://judge.hkoi.org/task/E2811P · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the starter program: Repeat the update (a, b) = (b, a + b) exactly K times. The right-hand side must use the values of a and b before the update: the new a is the old b, and the new b is the old a plus the old b.

## Input

Two lines: the first contains two integers a and b separated by one space; the second contains K, the number of updates.

## Output

Output a and b after K updates, separated by a single space.

## Constraints

- -10^9 ≤ a, b ≤ 10^9
- 0 ≤ K ≤ 60

## Samples

### Sample 1

Input:
```
3 5
5
```

Output:
```
34 55
```

### Sample 2

Input:
```
7 11
0
```

Output:
```
7 11
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
