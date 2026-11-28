# D210 — Area of polygon

Source: https://judge.hkoi.org/task/D210 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given the coordinates of an N-sided polygon in anti-clockwise order, calculate its area using the Shoelace Formula.

## Input

Line 1: N. Each of the following N lines contains two integers Xi and Yi, the coordinates of the i-th vertex.

## Output

Output the area of the polygon corrected to 1 decimal place.

## Constraints

- 3 ≤ N ≤ 100
- -1000 ≤ Xi, Yi ≤ 1000

## Samples

### Sample 1

Input:
```
3
-1 1
1 1
0 2
```

Output:
```
1.0
```

### Sample 2

Input:
```
4
-1 -1
1 -1
1 0
0 0
```

Output:
```
1.5
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
