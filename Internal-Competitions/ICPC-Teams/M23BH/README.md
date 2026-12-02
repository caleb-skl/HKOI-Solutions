# M23BH Homogeneous Construction

Source: [HKOI Online Judge — M23BH](https://judge.hkoi.org/task/M23BH) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

A connected graph (1 ≤ N, M ≤ 10⁵) has vertex heights h and edge weights w, with the cost of traversing an edge u–v from u to v equal to w + h_v − h_u (direction-dependent; the reverse cost is w + h_u − h_v). Given only the graph and D_1..D_N (0 ≤ D_i ≤ 10⁶), the shortest distances from vertex 1 under some original assignment, output new heights H_i and weights W_i, each in [1, 10⁹], whose induced shortest distances from vertex 1 are exactly D. A valid construction is guaranteed to exist.

Sample: N = 3, D = (0, 5, 9), triangle — the page's own construction H = (5, 3, 6), W = (7, 1, 14) gives costs 5, 4, 15 and distances 0, 5, 9.

## Answer

[solution.cpp](solution.cpp). Along any path the height terms telescope, so dist(1, v) = H_v − H_1 + (shortest-path weight from 1 to v in the undirected W-metric). Choose T_v = the BFS hop-depth of v from vertex 1 and set W_e = max(1, |T_u − T_v|): the W-distance from 1 to v is then exactly T_v (BFS tree paths achieve it, and W_e ≥ |T_u − T_v| on every edge gives the matching lower bound by the triangle inequality). Setting H_v = D_v + H_1 − T_v with H_1 = 200000 yields dist(1, v) = D_v for every v; all heights lie in [1, 1.2×10⁶] since 0 ≤ D_v ≤ 10⁶ and T_v ≤ N − 1, and every directed cycle has cost Σ W_e > 0, so the distances are well defined. Note the naive choice H = D fails (it forces the W-distance to be 0), and D need not increase along edges — local minima of D away from vertex 1 exist — which is why the depth-based potential is used instead. Verified on the sample instance and 200 randomly generated instances (random graph, heights and weights, D computed by Bellman–Ford), checking the output bounds and recomputing all distances from the produced H and W.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
