# M0722 Nations

Source: [HKOI Online Judge — M0722](https://judge.hkoi.org/task/M0722) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Process R operations (1 ≤ R ≤ 3000). Initially there are no cities. NEW c₁ … c_M creates city M + 1 in a new nation of its own, with a flight of cost cᵢ to each existing city i (cᵢ ≤ 10000). MERGE x y merges the nations of cities x and y. QUERY x y asks the minimum cost to travel from city x to city y, where flights inside one nation are free and flights may be chained. At any time there are at most 100 nations. Print one line per QUERY.

Sample: operations NEW / NEW 1 / NEW 2 4 / QUERY 1 3 / QUERY 2 3 / MERGE 1 3 / QUERY 2 3 / NEW 1 1 1 / QUERY 1 4 → `2`, `3`, `1`, `1`.

## Answer

[solution.cpp](solution.cpp). Nations are the real graph nodes — travel inside one is free, so a query is the shortest flight path between two nations. An all-pairs distance matrix over nations (≤ 100 live) is maintained incrementally: inserting a nation takes one min-plus pass against the closed matrix plus a relaxation through the new node, and merging two nations takes the element-wise minimum of their rows plus a relaxation through the merged node — O(nations²) per operation. A disjoint-set union tracks each city's nation. Verified against a per-query Dijkstra on the raw city graph (with free intra-nation travel) on 60 random operation sequences (0 mismatches); the sample reproduces. (Flights are undirected, as the sample confirms; the statement does not say so explicitly.)

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
