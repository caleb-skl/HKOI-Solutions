# E4511P — Independent Grid Rows (Python)

Source: https://judge.hkoi.org/task/E4511P · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

DEBUG task: the supplied program builds an H × W grid of zeroes with `grid = [[0] * W] * H`, which makes every row the same list object, so setting one cell changes that cell in every row. Fix the DEBUG line so each row is an independent list (e.g. a comprehension), then set the cell at 1-based row R, column C to V and print the grid.

## Input

Line 1: H and W. Line 2: R, C and V — the 1-based row and column of the cell to change, and its new value.

## Output

Print H lines, each with W space-separated integers.

## Constraints

- 1 ≤ H, W ≤ 10
- 1 ≤ R ≤ H
- 1 ≤ C ≤ W
- -10^9 ≤ V ≤ 10^9

## Samples

### Sample 1

Input:
```
3 4
2 3 7
```

Output:
```
0 0 0 0
0 0 7 0
0 0 0 0
```

### Sample 2

Input:
```
1 1
1 1 -5
```

Output:
```
-5
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
