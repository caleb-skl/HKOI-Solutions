# I1623 — Aliens

Source: https://judge.hkoi.org/task/I1623 · Time limit: 2.000 s · Memory limit: 512 MB

## Problem

A satellite has divided an M × M grid of unit cells (rows and columns numbered 0 … M−1) and identified N points of interest; point i is in cell (r_i, c_i), and a cell may contain several points. The satellite can take at most K high-resolution photos. A photo must satisfy: its shape is a square; two opposite corners of the square both lie on the main diagonal of the grid (the diagonal from the top-left to the bottom-right corner); and every cell is either completely inside or completely outside the photo. So a photo is exactly a block of cells (s, t) with a ≤ s ≤ b and a ≤ t ≤ b for some 0 ≤ a ≤ b ≤ M−1. A cell photographed several times is transmitted only once. Choose at most K photos so that every cell containing a point of interest is photographed at least once, minimising the total number of distinct photographed cells.

## Input

The first line contains N, M and K (the number of points, the grid size, and the maximum number of photos). Each of the next N lines contains r_i and c_i.

## Output

A single integer: the smallest possible total number of cells photographed at least once.

## Samples

Sample 1 input:
```
5 7 2
0 3
4 4
4 6
4 5
4 6
```
Sample 1 output:
```
25
```
(The points lie in the four cells (0, 3), (4, 4), (4, 5), (4, 6). A 6 × 6 photo over (0, 0)–(5, 5) plus a 3 × 3 photo over (4, 4)–(6, 6) transmits 41 distinct cells; the optimum is a 4 × 4 photo over (0, 0)–(3, 3) plus the same 3 × 3 photo: 16 + 9 = 25.)

Sample 2 input:
```
2 6 2
1 4
4 1
```
Sample 2 output:
```
16
```
(Any valid photo containing one of the points (1, 4), (4, 1) contains the other as well; one 4 × 4 photo suffices.)

## Constraints

1 ≤ K ≤ N in all cases. (The full subtask table continues below the samples on the page.)

## Notes

The archived program reduces each point cell (r, c) to the diagonal interval [min(r, c), max(r, c)] that a photo must contain, discards intervals contained in others, and runs the standard DP over the remaining intervals (sorted by left end, with strictly increasing right ends): a photo covering a consecutive group of intervals is tight against the group's outer ends, and consecutive photos overlap in a square whose side is the overlap of their intervals. The DP is O(K n²) in the number n of remaining intervals; the largest constraints are usually handled with the same DP plus parametric search (the "Aliens trick"). It reproduces both samples and was verified against brute-force enumeration of photo sets on small grids. The page's footer: "Copyright IOI 2016 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Copyright IOI 2016 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence (as stated on the judge).
