# E2982 — Accumulating Adjacent Pair Results

Source: https://judge.hkoi.org/task/E2982 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given an open chain of N points (xᵢ, yᵢ), compute for each consecutive pair the cross-difference termᵢ = xᵢ·yᵢ₊₁ − yᵢ·xᵢ₊₁, and output the total sum over the N−1 consecutive transitions. Do not add a cyclic closure term from point N back to point 1.

## Input

N+1 lines: N, then N lines each containing xᵢ and yᵢ separated by a space.

## Output

Output the total cross sum.

## Constraints

- 2 ≤ N ≤ 20
- -1000 ≤ xᵢ, yᵢ ≤ 1000

## Samples

### Sample 1

Input:
```
3
0 0
2 3
5 1
```

Output:
```
-13
```

### Sample 2

Input:
```
2
1 4
3 2
```

Output:
```
-10
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
