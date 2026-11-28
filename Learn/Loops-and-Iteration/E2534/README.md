# E2534 — Solid Diamond

Source: https://judge.hkoi.org/task/E2534 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Print a solid diamond of `#` characters: 2N−1 rows, growing one hash wider on each side per row until the middle row (2N−1 hashes), then shrinking symmetrically. Each row is one consecutive block of hashes centred with leading spaces.

## Input

One line with one integer N.

## Output

2N−1 lines forming the diamond; row widths 1, 3, ..., 2N−1, ..., 3, 1 with leading spaces N−1, ..., 0, ..., N−1.

## Constraints

- 1 ≤ N ≤ 100

## Samples

### Sample 1

Input:
```
3
```

Output:
```
  #
 ###
#####
 ###
  #
```

### Sample 2

Input:
```
1
```

Output:
```
#
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
