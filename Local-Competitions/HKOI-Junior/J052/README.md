# J052 Whirlpool

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J052). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A flow spirals through an N × N grid from (1, 1) — right along the top row, down the right column, and so on inward, never revisiting a cell. Given M obstacle cells (N up to 10⁹, M up to 10⁵), find the first obstacle the flow encounters.

## Answer

Compute each obstacle's spiral index in O(1): its ring is k = min(x, y, N+1−x, N+1−y), the ring is the border of the square from (k, k) to (N+1−k, N+1−k) with side s = N − 2(k−1), the cells before the ring number N² − s², and the offset within the ring follows from which side the cell lies on (top row, right column, bottom row, left column, in traversal order). Output the obstacle with the smallest index.

Validation: the sample reproduces ((4, 2) at spiral step 23, ahead of (3, 3) at step 25), and 50 random small grids agree with an explicit spiral walk. Nothing was submitted to the judge; solutions are written and tested locally only.
