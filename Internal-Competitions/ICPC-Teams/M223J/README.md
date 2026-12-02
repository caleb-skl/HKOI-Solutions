# M223J Journey to Wrenally

Source: [HKOI Online Judge — M223J](https://judge.hkoi.org/task/M223J) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

A connected graph has N cities and M roads (1 ≤ N, M ≤ 10⁵); city i carries profit P_i (1 ≤ P_i ≤ 10⁹). For each of Q queries (1 ≤ Q ≤ 10⁵) with endpoints X_i ≠ Y_i, KK travels from X_i to Y_i along some simple path, unknown to you; you wait at one city and are guaranteed to meet him iff that city lies on every simple X_i–Y_i path. Output the largest profit over such cities for each query.

Sample: N = 6, P = 6 4 2 1 3 5, queries (3, 2) and (2, 6) → 6 and 5. (The sample input lists the road 1–2 twice, once in each direction.)

## Answer

[solution.cpp](solution.cpp). The cities on every X–Y path are X, Y and the articulation vertices separating them. In the block-cut tree — the bipartite tree of vertex nodes and biconnected-component nodes, built here with an iterative edge-stack DFS — the vertex nodes on the unique path between the X node and the Y node are exactly those cities: every X–Y path traverses the components on that tree path in order and passes through the articulation vertices joining them, while no vertex inside a single component is unavoidable. Each query is then a path-maximum query (weights P_v on vertex nodes, 0 on component nodes), answered by binary lifting in O(log N). Duplicate roads do not change the set of simple paths and are deduplicated first. Verified on the sample and 200 random tiny graphs (including duplicated edges) against intersection of all simple paths per query.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
