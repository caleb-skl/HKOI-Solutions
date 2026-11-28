# E2532 — Cells with Coordinate Sum Below K

Source: https://judge.hkoi.org/task/E2532 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a grid with H rows and W columns, count how many cells have coordinate sum r + c strictly less than K (rows and columns 0-based; r + c = K does not count). H and W can be up to 10^9, so the archived solution uses a closed-form count instead of iterating over cells.

## Input

One line with three integers H, W and K, separated by spaces.

## Output

A single integer: the number of cells with r + c < K.

## Constraints

- 1 ≤ H ≤ 10^9
- 1 ≤ W ≤ 10^9
- 0 ≤ K ≤ 2 × 10^9

## Samples

### Sample 1

Input:
```
2 3 3
```

Output:
```
5
```

### Sample 2

Input:
```
3 3 0
```

Output:
```
0
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
