# M1422 God of Fortune

Source: [HKOI Online Judge — M1422](https://judge.hkoi.org/task/M1422) · Standard I/O.

## Problem

A tree of n families is rooted at node 1, each node with an initial luck index l_i. Commands (m of them): `1 x c` adds c to node x, −c to its children, +c to its grandchildren, and so on, alternating in sign down the whole subtree; `2 x` asks for the current luck index of node x. (n, m ≤ 200,000.)

## Answer

[solution.cpp](solution.cpp). An update at an ancestor u contributes c·(−1)^{depth(v)−depth(u)} to a descendant v, which factorises as (−1)^{depth(v)} · (c·(−1)^{depth(u)}). So an Euler tour plus a Fenwick tree with range add / point query over subtrees handles everything: an update adds c·(−1)^{depth(x)} over the subtree of x, and a query at v answers l_v + (−1)^{depth(v)} · (point value at tin[v]). O((n + m) log n), 64-bit values.

Validated against a naive simulation on 120 random small trees with mixed commands (0 mismatches). Sample: → 3, 3, 0.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
