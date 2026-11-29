# R001 Project of Migration

Source: [HKOI Online Judge — R001](https://judge.hkoi.org/task/R001) · Japanese Olympiad in Informatics 2013/2014, JOI Open Contest, Contest Day 2 · Output-only task

## Problem

There are N ethnic groups and M friendly pairs between them. On a star there are L ≥ N resident areas at given points in the plane, no three of them collinear. Each group is allocated a distinct area, and for every friendly pair a straight railway track joins the two groups' areas. Find an allocation that minimises the number of pairs of tracks that intersect each other (each intersecting pair counts once, even if several tracks meet at one point).

The judge version has five fixed input cases; for each, an output file with the allocation is submitted. Scoring per case, with C the number of intersecting pairs and case parameters S and T: score 0 if C > T; ⌊1 + 19·((T − C)/(T − S))²⌋ if S < C ≤ T; 20 if C ≤ S.

| Case | N | M | L | S | T |
|---|---|---|---|---|---|
| 1 | 30 | 50 | 60 | 25 | 100 |
| 2 | 125 | 124 | 300 | 0 | 75 |
| 3 | 200 | 2000 | 400 | 110000 | 250000 |
| 4 | 250 | 350 | 250 | 400 | 2000 |
| 5 | 300 | 1600 | 500 | 72000 | 150000 |

## Input

One case in this format: first N and M; then M lines A_j B_j (a friendly pair); then L; then L lines X_i Y_i (the area coordinates, 1 ≤ X_i, Y_i ≤ 100000). The friendly graph is connected.

## Output

N lines: the k-th line is the area allocated to group k.

## Samples

Input:
```
6 10
1 2
1 3
1 4
1 5
1 6
2 4
2 6
3 4
3 5
4 6
7
2 1
2 5
4 3
6 7
7 3
8 5
9 1
```
The page's example output (1, 5, 4, 2, 7, 3) gives 2 intersecting pairs. Note: exhaustive search shows this sample instance in fact admits an allocation with 0 intersecting pairs, and the archived program finds one.

## Answer

[solution.py](solution.py) — reads one instance in the input format above and prints an allocation. Groups are placed greedily, highest degree first, each on the free area minimising crossings with already-placed neighbours; then local search repeatedly moves a group to a free area or swaps two groups' areas whenever the exact crossing count (orientation tests; no three points are collinear) drops. Verified to reach the brute-force optimum on the sample instance and on random small instances.

---
*Statement summarised from the task page. Copyright JOI organizer. Task used under fair use as a license was not specified.*
