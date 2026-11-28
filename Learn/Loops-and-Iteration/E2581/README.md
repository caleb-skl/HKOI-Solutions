# E2581 — Upper Half of a Hollow Diamond

Source: https://judge.hkoi.org/task/E2581 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Print the upper half of a hollow diamond of `#` characters. Row i (i = 0, 1, ..., M) has M−i leading spaces; row 0 is a single `#`, and each later row is two `#` characters separated by 2i−1 spaces. When M = 0 there is just one row with a single `#`.

## Input

One line with one integer M.

## Output

M+1 lines forming the upper half of the hollow diamond.

## Constraints

- 0 ≤ M ≤ 100

## Samples

### Sample 1

Input:
```
2
```

Output:
```
  #
 # #
#   #
```

### Sample 2

Input:
```
0
```

Output:
```
#
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
