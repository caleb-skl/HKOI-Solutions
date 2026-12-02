# M2224 Cover the Graffiti

Source: [HKOI Online Judge — M2224](https://judge.hkoi.org/task/M2224) · Standard I/O task (no language restriction). (The visible subtasks cap D at 400; a hidden subtask 6 raises D to 1000 for N = 2, and the solution below is fast enough for that.)

## Problem

A D × D wall has some cells painted (at least two). Cover every painted cell with EXACTLY N axis-aligned cell rectangles (N = 1 or 2; rectangles may overlap and may have different sizes). Minimise the SUM of the rectangles' areas, overlaps counted per rectangle.

Input: D N, then D strings of length D over `X` (painted) and `.` (empty). Output the minimum total area.

Constraints: 2 ≤ D ≤ 1000; N = 1 or 2.

## Samples

Sample 1 (N = 1): X at (1,2), (3,4), (4,2) → bounding box 4 × 3 = **12**
```
4 1
.X..
....
...X
.X..
```

Sample 2 (N = 1): X at (2,3), (3,2), (3,4), (4,3) → 3 × 3 = **9**
```
5 1
.....
..X..
.X.X.
..X..
.....
```

Sample 3 (N = 2): a 1 × 3 column plus a 1 × 1 cell → **4**
```
4 2
....
.X..
.X..
.XX.
```

Sample 4 (N = 2): a 3 × 3 over rows 1–3, cols 1–3 plus a 2 × 2 over rows 3–4, cols 3–4, overlapping at (3,3) → **13** (the statement notes overlap is necessary here)
```
4 2
XXX.
X...
X.XX
..XX
```

## Answer

[solution.cpp](solution.cpp) — For N = 1 the answer is the bounding box of all painted cells. For N = 2, shrinking each rectangle to the bounding box of the painted cells assigned to it never hurts, so the problem becomes a partition of the painted cells into two groups minimising area(bbox G1) + area(bbox G2), with an empty group still costing 1 (a useless 1 × 1 sheet), which gives the fallback totalArea + 1.

Not every partition needs to be tried. Take an optimal partition with both boxes shrunk. Each of the four sides of the overall bounding box B is attained by a cell of G1 or of G2, so one group, say G*, attains at least two sides of B. Moving every painted cell inside bbox(G*) into G* leaves G*'s box unchanged and can only shrink the other box, so G* = S ∩ bbox(G*) with bbox(G*) flush with B in at least two sides:

- two **opposite** sides flush → G* is a **band**: all painted cells whose column (resp. row) lies in an interval;
- two **adjacent** sides flush → G* is a **corner group**: the painted cells inside a rectangle anchored at a corner of B.

Bands alone do not suffice: in Sample 4 every band or straight split costs at least 14, while the optimum 13 uses the bottom-right corner group {(3,4), (4,3), (4,4)} (the shared cell (3,3) can sit in either group without changing either box). So the solution enumerates both families. Column and row bands are evaluated in O(P²) (P = number of distinct painted columns/rows) with prefix/suffix aggregates for the complementary box. Corner groups for all four corners are evaluated with a 2D prefix bounding-box DP over the compressed grid in O(Pr · Pc); the complement of a corner group is a union of a row strip and a column strip, whose boxes come from suffix aggregates. Total O(D² + K) time for K painted cells.

Testing: all four samples match exactly. The algorithm was verified against brute-force ground truth **exhaustively for every painted subset of size ≥ 2 on all grids with D ≤ 4** (65,519 subsets at D = 4, ground truth = minimum over all pairs of cell rectangles, computed by SOS DP over coverage masks), and against partition enumeration on 400 random grids with D ≤ 7 and K ≤ 14 painted cells — no mismatches. N = 1 was checked against the plain bounding box on every exhaustive subset as well. Performance at the hidden-subtask limit: D = 1000 with all 10^6 cells painted solves in ≈ 0.26 s, and D = 1000 with K = 2 in ≈ 0.001 s.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
