# E4612 — Swap Two Grid Rows

Source: https://judge.hkoi.org/task/E4612 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a grid of h rows and w columns and two 0-based row indices r1 and r2, swap those two rows and print the resulting grid.

## Input

Line 1: h and w. Then h lines, each with w integers. Last line: r1 and r2, the 0-based rows to swap.

## Output

Print h lines, each with w integers separated by a single space.

## Constraints

- 1 ≤ h, w ≤ 100
- -1,000 ≤ each grid value ≤ 1,000
- 0 ≤ r1, r2 < h

## Samples

### Sample 1

Input:
```
3 3
1 2 3
4 5 6
7 8 9
0 2
```

Output:
```
7 8 9
4 5 6
1 2 3
```

### Sample 2

Input:
```
2 2
10 20
30 40
0 1
```

Output:
```
30 40
10 20
```

### Sample 3

Input:
```
2 3
5 6 7
8 9 10
1 1
```

Output:
```
5 6 7
8 9 10
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
