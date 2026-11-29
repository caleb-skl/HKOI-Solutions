# M2651 Introvert Leaving

Source: [HKOI Online Judge — M2651](https://judge.hkoi.org/task/M2651) · Time limit: 4.000 s · Memory limit: 1024 MB · C++20 only

## Problem

An N×M grid has noise level A[r][c] in each cell. A person in a cell may step to an adjacent cell or leave the grid; moving onto a cell of noise x (or leaving, which counts as noise 0) requires enduring noise x. The leaving cost of a cell is the minimum, over all routes from the cell to the outside, of the maximum noise endured along the route (the starting cell counts). A query adds a tunnel between two distinct cells: a person in either cell may instantly move to the other at no extra cost (the tunnel is bidirectional and reusable), and asks for the sum of the leaving costs of all cells with that tunnel in place. Each query is independent.

Implement in `solution.cpp`: `void init(int N, int M, int[][] A)`, called once, and `int64 leaving_costs(int r0, int c0, int r1, int c1)`, called once per query with 0-based indices, returning the total leaving cost for that query.

## Sample grader

Input: N M; the grid; Q; then Q lines r0 c0 r1 c1. Output: one returned total per line.

## Samples

Input:
```
4 5
9 8 9 2 9
9 1 9 1 9
9 9 3 9 9
9 9 9 9 9
3
0 0 0 1
1 1 1 3
2 2 0 1
```
Output:
```
164
158
163
```

## Constraints

1 ≤ N, M ≤ 10^6 with 2 ≤ N×M ≤ 10^6; 0 ≤ A[r][c] ≤ 10^9; 1 ≤ Q ≤ 10^6.

Subtasks: (1) 12 pts, N×M ≤ 1000, Q ≤ 30; (2) 17 pts, N×M ≤ 200000, Q ≤ 30; (3) 15 pts, A[r][c] ≤ 20; (4) 19 pts, the first endpoint of every query lies on the border; (5) 19 pts, N×M ≤ 200000, Q ≤ 200000; (6) 18 pts, no additional constraints.

## Answer

[solution.cpp](solution.cpp) — With edge weights w(u, v) = max(A[u], A[v]), a cell's leaving cost is its minimum bottleneck to the border, and cell-to-cell bottlenecks are preserved by a minimum spanning tree of the grid graph. init() builds that MST (Kruskal) and computes every leaving cost with a multi-source minimax Dijkstra from the border cells. For a tunnel (p, q), the new cost of any cell v in the MST-plus-tunnel graph is min( c(v), max(D(v,p), c(q)), max(D(v,q), c(p)) ), where D(x, y) is the maximum A on the MST path between x and y; two traversals of the MST evaluate it for all cells in O(N×M) per query. Verified on the worked example (164, 158, 163) and against a per-query minimax Dijkstra on 348 random small-grid queries. The linear per-query cost covers the small and medium subtasks; the largest ones (Q up to 10^6) would need a faster query structure.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
