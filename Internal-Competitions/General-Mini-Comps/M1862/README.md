# M1862 Little Patterns, Big Canvas

Source: [HKOI Online Judge — M1862](https://judge.hkoi.org/task/M1862) · Standard I/O, 2.0 s, 256 MB.

## Problem

An n×n board (n ≤ 2×10^5) is given as n strings of `0`/`1`. It is guaranteed that row i and column i contain equally many `1`s, and that the `1`s in every row and every column form one contiguous pattern. Each second, at most 2 unpainted `1`-cells that share neither a row nor a column can be painted. Find the minimum number of seconds needed to paint all `1`-cells.

## Sample

```
3
110
110
101
-> 3
```

## Answer

[solution.cpp](solution.cpp) — The answer is max(⌈M/2⌉, max row sum), where M is the total number of `1`s. The two bounds are immediate: at most two cells are painted per second, and the cells of any single row must be painted in distinct seconds. They are also sufficient: viewing the `1`-cells as edges of the bipartite graph between rows and columns, a schedule is a partition of the edges into groups of size ≤ 2 that are matchings; a pairwise-intersecting family of edges in a bipartite graph is always a star, so the maximum-degree (fullest row/column) is the only obstruction to pairing edges up beyond the ⌈M/2⌉ count bound. The formula was verified exhaustively against subset-DP schedules for all valid boards up to n = 4 and on thousands of random bipartite graphs. The solution just counts the `1`s and the fullest row, in time proportional to the input size.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
