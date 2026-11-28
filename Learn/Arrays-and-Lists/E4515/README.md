# E4515 — Change One Cell

Source: https://judge.hkoi.org/task/E4515 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given an H × W numeric grid, set the cell at 1-based row R, column C to the new value V, then output the entire grid after the change.

## Input

Line 1: H and W. Then H lines, each with W space-separated integers. Last line: R, C and V — the 1-based row and column of the cell to change, and its new value.

## Output

Print H lines, each with W space-separated integers.

## Constraints

- 1 ≤ H, W ≤ 10
- Each grid value is between -10^9 and 10^9
- 1 ≤ R ≤ H
- 1 ≤ C ≤ W

## Samples

### Sample 1

Input:
```
2 3
1 2 3
4 5 6
2 1 99
```

Output:
```
1 2 3
99 5 6
```

### Sample 2

Input:
```
1 2
10 20
1 1 -50
```

Output:
```
-50 20
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
