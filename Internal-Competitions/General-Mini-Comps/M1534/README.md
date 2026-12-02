# M1534 Edges in MST

Source: [HKOI Online Judge — M1534](https://judge.hkoi.org/task/M1534) · Standard I/O. (From Codeforces 160D.)

## Problem

Given a connected weighted undirected graph without loops or multiple edges, classify each edge: print 2 if it belongs to every MST, 1 if it belongs to at least one MST but not all, and 0 if it belongs to no MST. (M ≤ 10^5, w_i ≤ 10^6.)

## Answer

[solution.cpp](solution.cpp). Kruskal by weight groups: for one group, contract the DSU components built from lighter edges. An edge whose endpoints are already in one component is in no MST (0). In the contracted multigraph of the group, bridges belong to every MST (2) and all other edges to some MST (1) — found with an iterative low-link DFS per group. Then union the group's endpoints and move on.

Validated against exhaustive spanning-tree enumeration on 250 random small graphs (0 mismatches), and runs 10^5-edge instances in well under a second. Note the judge page's Submit button for this task is disabled (the submit route returns 404); the solution follows the statement as printed. Samples: → 0, 2, 1, 1, 2; → 2, 2, 0; → 1, 1, 1.

---
*Statement summarised from the task page. Copyright Codeforces; the task statement is used under the Codeforces licence (see the task page).*
