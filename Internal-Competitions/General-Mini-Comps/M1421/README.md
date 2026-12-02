# M1421 Trade Zone

Source: [HKOI Online Judge — M1421](https://judge.hkoi.org/task/M1421) · Standard I/O.

## Problem

n cities are divided into k trade zones: zone 1 is cities 1..c_1, zone 2 the next c_2 cities, and so on. There are m bidirectional roads with non-negative travelling fees (multiple roads between the same pair are allowed). A law requires that from any city there is a path with total cost 0 to every other city in the same zone. If anyone violates the law, output `No`. Otherwise output `Yes` and the k × k matrix d, where d[i][j] is the minimum travelling cost from zone i to zone j, or −1 if there is no path. (n, m ≤ 10^5, k ≤ 100; road costs up to 10^9 in one statement version, 10^4 in the other — 64-bit distances are used.)

## Answer

[solution.cpp](solution.cpp). A 0-cost path uses only 0-cost roads (fees are non-negative), so the law holds iff every zone's cities lie in a single connected component of the 0-cost subgraph — checked with a DSU over 0-cost roads. The statement does not restrict the path's intermediate cities to the zone, and this implementation follows that literal reading. The distance matrix is then the graph distance between city sets: one multi-source Dijkstra per zone (all its cities start at distance 0); d[i][j] is the distance of the first city of zone j settled by the search, or −1 if none is reached.

Validated against a BFS + per-city Dijkstra brute force on 200 random small instances (0 mismatches). Samples: → Yes / 0 2 / 2 0; → Yes / 0 -1 / -1 0; → No.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
