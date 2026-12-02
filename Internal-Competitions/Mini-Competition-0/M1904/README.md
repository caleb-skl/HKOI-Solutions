# M1904 Zero and Speed Dating

Source: [HKOI Online Judge — M1904](https://judge.hkoi.org/task/M1904) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

N people stand in a circle with distinct ratings a_i (N ≤ 5×10⁵, a_i ≤ 10¹⁸). Each round: take the adjacent pair (wrap-around included) minimising |a_i − a_j|, breaking ties by the pair's smaller member; remove that smaller member. Output the removed values in order.

Samples: `1 2 3 4 5` → 1 2 3 4; `2 7 6 1 4` → 6 2 1 4.

## Answer

[solution.cpp](solution.cpp). Doubly linked list plus a priority queue of pairs keyed by (difference, smaller member) — a strict total order on live pairs, since two pairs sharing a smaller member would need equal differences to two distinct neighbours. Stale entries are skipped by checking liveness and adjacency. Verified against naive simulation.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
