# M1705 Slippery Stage

Source: [HKOI Online Judge — M1705](https://judge.hkoi.org/task/M1705) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

On a grid up to 60×60 with cell slipperiness S (0–100), a dancer must visit K + 1 given points in order (K ≤ 10⁵), moving 4-directionally. The total risk is the sum of S over the traversed cells, counted per traversal. Minimise it.

Samples: 14 and 37.

## Answer

[solution.cpp](solution.cpp). The samples pin the counting: a junction cell is counted ONCE, so the total is S(start) plus per-leg minima where a leg's cost counts entered cells only (start excluded, end included). Legs are independent; Dijkstra from each distinct leg start (≤ 3600) with move cost S(entered cell), then sum. Verified against a per-leg Dijkstra on random grids.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
