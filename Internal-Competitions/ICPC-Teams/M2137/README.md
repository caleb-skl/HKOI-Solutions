# M2137 Homeland Railway

Source: [HKOI Online Judge — M2137](https://judge.hkoi.org/task/M2137) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

N cities (2 ≤ N ≤ 5000) and M railway companies (1 ≤ M ≤ 50); company i operates L_i lines (Σ L_i ≤ 2×10⁵), each an undirected line between two cities with ticket price t (1 ≤ t ≤ 10⁹). If the previous line travelled was operated by company i and the next by company j, the next ticket is discounted by d_ij (0 ≤ d_ij ≤ 10⁹), floored at free: the price paid is max(t − d_ij, 0). Find the minimum total cost of travelling from city 1 to city N. The first line gets no discount, and the network is connected.

Sample: N = 4, M = 2 → 18 (10 full price, then 10 − 2, then 1 − 3 floored to 0).

## Answer

[solution.cpp](solution.cpp). Dijkstra over states (city, company of the last line used), plus a dummy start company whose discounts are all 0 so the first line costs full price. Note the statement sets **no** restriction to simple paths: revisiting cities is allowed, and it can pay — a cheap first leg can unlock a discount that makes later legs free, so walks (not just simple paths) must be considered, which the state graph handles naturally. Verified on the sample and 150 random tiny instances against an independent state-graph Dijkstra. (An early validator draft that brute-forced simple paths only disagreed exactly on such detour cases; the state-graph reading is the correct one.)

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
