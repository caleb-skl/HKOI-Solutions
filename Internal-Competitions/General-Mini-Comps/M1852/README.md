# M1852 Parallel Traders

Source: [HKOI Online Judge — M1852](https://judge.hkoi.org/task/M1852) · Standard I/O, 1.000 s, 256 MB.

## Problem

Tree with city prices p_i ≤ 10^5 and road tariffs c_i ≤ 1000 (N, Q ≤ 1.5×10^5). For each trip u → v along the unique path, the trader may buy one phone at any city on the path and sell it at a later city on the path; a road's tariff is paid **only while carrying the phone** (i.e. only on the roads between the buy and sell cities). Profit = sell price − buy price − tariffs between them; output the maximum profit, or 0. Input format: N, then the prices, then the N−1 roads, then Q, then the trips.

Note: this page was served in two different versions during research — the first load described the tariff as the whole u-to-v path and gave a different input format and a different Sample 1 tree (a chain), under which the samples are mutually inconsistent. The version archived here (tariff only while carrying; Sample 1 has edges 1-2, 2-3, 3-4, 3-5) is the one seen on re-reading, and it is fully consistent with both samples.

## Samples

```
5 / 1 10 8 20 4 / roads (1-2,0) (2-3,0) (3-4,0) (3-5,0) / trips (1,2) (2,1) (2,4) (2,5) (5,3) (2,5)
-> 9 0 12 0 4 0
5 / 1 10 8 20 4 / roads (1-2,5) (2-3,0) (3-4,11) (4-5,3) / trips (1,5) (3,4) (5,4) (2,4)
-> 4 1 13 1
```

## Answer

[solution.cpp](solution.cpp) — Let D[x] be the tariff distance from the root and w = LCA(u, v). For a buy at x and sell at y on the path: if y is an ancestor of x, profit = (p_y + D_y) − (p_x + D_x); if x is an ancestor of y, profit = (p_y − D_y) − (p_x − D_x); if x is on the upward part and y on the downward part, profit = (p_y − D_y) − (p_x + D_x) + 2D_w. So with A = p − D and B = p + D, each path segment is summarised by (min, max, best increase, best decrease) of both A and B, merged in travel order via heavy-light decomposition and a segment tree. The answer combines the upward part's best B-increase, the downward part's best A-increase, and the cross term maxA_down − minB_up + 2D_w, floored at 0. Verified against both samples and a path-enumeration reference on 150 random trees.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
