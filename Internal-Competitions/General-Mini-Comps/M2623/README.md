# M2623 Clearing Pests

Source: [HKOI Online Judge — M2623](https://judge.hkoi.org/task/M2623) · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There are N plots and M pests in total; every pest hides in one plot. Finn's record Xi for plot i says: Xi = 0 — the plot is empty; Xi = −1 — the plot holds one or more pests; Xi ≥ 1 — the plot holds exactly Xi pests. Given all the Xi and M, output 1 if the number of pests in each plot is uniquely determined, −1 if more than one distribution fits, and 0 if no distribution fits.

## Input

First line: N, M. Second line: X1 … XN.

## Output

A single integer: 1, −1 or 0 as above.

## Samples

Input:
```
1 5
-1
```
Output:
```
1
```

Input:
```
5 10
3 1 4 1 5
```
Output:
```
0
```

Input:
```
3 150
100 100 -1
```
Output:
```
0
```

Input:
```
2 100
-1 -1
```
Output:
```
-1
```

## Constraints

1 ≤ N ≤ 10^5; 0 ≤ M ≤ 10^9; −1 ≤ Xi ≤ M.

Subtasks: (1) 7 pts, N = 1 and X1 ≠ −1; (2) 12 pts, N = 1; (3) 14 pts, no Xi equals −1; (4) 31 pts, exactly one Xi equals −1; (5) 25 pts, N = 2 and X1 = X2 = −1; (6) 11 pts, no additional constraints.

## Answer

[solution.py](solution.py) — Let S be the sum of the known entries and u the number of −1 entries; the remaining R = M − S pests must be split among the u unknown plots, each getting at least 1. If u = 0 the record is consistent only when R = 0 (unique) and impossible otherwise. If u ≥ 1: R < u means no distribution; u = 1 (the single unknown plot takes all of R) or R = u (every unknown plot holds exactly 1) makes it unique; anything else admits several distributions. Verified on all four samples and against brute-force enumeration on 2,000 random small instances.

Note: this task's page was also observed serving a completely different problem under the same title (a tree path query task). The version archived here is the one the page served consistently on repeated loads.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
