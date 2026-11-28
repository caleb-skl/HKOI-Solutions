# A102 — Sweep Line: Count Intersections

Source: https://judge.hkoi.org/task/A102 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given N horizontal line segments and M vertical line segments with endpoints on lattice points, find the number of intersections between a horizontal segment and a vertical segment. All horizontal segments are pairwise disjoint, and all vertical segments are pairwise disjoint.

## Input

The first line contains two integers N and M. Each of the following N lines contains three integers x_1, x_2, y: a horizontal segment from (x_1, y) to (x_2, y), with x_1 < x_2. Each of the following M lines contains three integers x, y_1, y_2: a vertical segment from (x, y_1) to (x, y_2), with y_1 < y_2.

## Output

Output a single integer, the number of intersection points.

## Samples

Sample 1 input:
```
3 4
1 4 3
3 5 5
2 6 2
2 3 6
3 2 4
5 4 5
1 1 4
```
Sample 1 output:
```
5
```

Sample 2 input:
```
4 9
5 6 10
1 6 8
3 10 7
1 6 4
1 2 6
2 4 7
5 3 7
7 1 9
3 2 7
8 7 8
6 5 8
9 4 7
4 3 9
```
Sample 2 output:
```
14
```

## Constraints

1 ≤ N, M ≤ 10^5; 1 ≤ x_1 < x_2 ≤ 5 × 10^5; 1 ≤ y, y_1, y_2, x ≤ 5 × 10^5; 1 ≤ y_1 < y_2 ≤ 5 × 10^5.

## Notes

Sweep a vertical line from left to right: a Fenwick tree over y holds the horizontal segments currently crossed by the sweep line (added at their x_1, removed after their x_2 — endpoints included, as lattice-point intersections count). Each vertical segment then contributes the number of active horizontals with y in [y_1, y_2].

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
