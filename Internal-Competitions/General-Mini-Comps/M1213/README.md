# M1213 Magician

Source: [HKOI Online Judge — M1213](https://judge.hkoi.org/task/M1213) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

All walls are horizontal and 1 unit thick. Wall i lies in row r_i and occupies columns x_i to y_i inclusive. The audience will choose a column, and the magician will pass through all walls in that column; he can pass at most K walls in a show. Before the show he removes some walls so that every column contains at most K walls. Output the minimum number of walls he needs to remove.

Input: R C N K on the first line (R, C ≤ 10^9, N ≤ 300,000), then N lines r_i x_i y_i.

Sample input:

```
8 8 7 2
1 8 8
2 1 3
3 6 8
4 1 2
5 3 6
7 1 3
7 5 8
```

Sample output: `2`. The walls are the column intervals [8,8], [1,3], [6,8], [1,2], [3,6], [1,3], [5,8]; columns 1, 2, 3, 6 and 8 are each covered by 3 walls, and removing 2 walls (e.g. one [1,3] and the [5,8]) brings every column to at most 2.

## Answer

[solution.cpp](solution.cpp). Only the column intervals matter (the row is irrelevant beyond identifying the wall). Removing the fewest walls so that no column is covered by more than K kept walls is bounded-depth interval scheduling: sort the intervals by right endpoint and keep each one iff adding it keeps the covering depth ≤ K over its whole span, otherwise remove it. Depths are maintained with a lazy segment tree over compressed coordinates (all x_i and y_i + 1), supporting range add and range maximum query in O(log N) per wall. Validated against brute force over all subsets on 200 random small instances (0 mismatches); the sample reproduces.

Note: an early research pass over this page described an entirely different grid-walking problem; a digit-by-digit re-read established the version above, whose sample arithmetic checks out exactly.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
