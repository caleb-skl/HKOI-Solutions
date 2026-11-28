# D406 — Remove duplicates

Source: https://judge.hkoi.org/task/D406 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a sequence of N integers, remove the duplicates, keeping only the first occurrence of each integer: 1 2 3 2 1 becomes 1 2 3.

## Input

Line 1: N. Line 2: N integers separated by spaces.

## Output

Line 1: K, the number of distinct integers. Line 2: the K integers after removing duplicates, in the order of their first occurrence, separated by spaces.

## Constraints

- 1 ≤ N ≤ 100000
- -1000000 ≤ each integer ≤ 1000000

## Samples

### Sample 1

Input:
```
1
50
```

Output:
```
1
50
```

### Sample 2

Input:
```
5
4 8 4 2 8
```

Output:
```
3
4 8 2
```

### Sample 3

Input:
```
3
-1 -1 -1
```

Output:
```
1
-1
```

### Sample 4

Input:
```
8
2 3 3 2 4 1 1 2
```

Output:
```
4
2 3 4 1
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
