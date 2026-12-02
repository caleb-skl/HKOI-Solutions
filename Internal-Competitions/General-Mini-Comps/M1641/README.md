# M1641 Inspectors

Source: [HKOI Online Judge — M1641](https://judge.hkoi.org/task/M1641) · Standard I/O. (Task from the 2014–15 East Central NA regional contest.)

## Problem

There are m test cases. Each gives n factories (2 ≤ n ≤ 100) with pairwise distances (positive integers ≤ 1000, satisfying the triangle inequality; input as an upper triangle). The factories must be partitioned into groups of at least two; each group is assigned to one child, who tours all factories in the group and returns to the start. Minimise the total tour length over all groups. Output `Case X: <minimum>` for each case.

## Answer

[solution.cpp](solution.cpp). In a metric space the optimum equals the **minimum-weight cycle cover** (the assignment problem): every group's optimal tour is a cycle through its factories, every cycle is a valid tour of its vertex set, and a 2-cycle (i, j) costs d(i, j) + d(j, i) = 2·d(i, j) — exactly the tour cost of a pair. So the two optima coincide. Setting the diagonal to infinity forbids singleton groups, and the Hungarian algorithm solves each case in O(n³).

Validated against brute force over all set partitions (with per-group TSP by permutation) on 60 random small metric instances (0 mismatches). Sample: both cases → 40.

---
*Statement summarised from the task page. Copyright 2014–15 East Central NA organizer. Task used under fair use as a license was not specified.*
