# M2221 Birthday Party

Source: [HKOI Online Judge — M2221](https://judge.hkoi.org/task/M2221) · Standard I/O task (no language restriction): read from stdin, write to stdout. Time limit 1.000 s, memory 256 MB.

## Problem

There are N cities joined by N − 1 roads forming a tree; the road between u and v has length w. City i stores a_i delicacies, and the guests from each city bring all of their city's delicacies to Bob's birthday party. If the party is held at city x, each delicacy travels along the unique path to x, taking w minutes on a road of length w, so the total cost is

cost(x) = Σ_i a_i · dist(i, x).

Choose a city minimising the total cost. Output the minimum cost on the first line and, on the second line, the city attaining it — the smallest such city if several tie.

Input: the first line contains N. Each of the next N − 1 lines contains u, v, w describing a road. The last line contains a_1, …, a_N.

Constraints: 1 ≤ N ≤ 10^5; 1 ≤ w ≤ 10^5; 1 ≤ a_i ≤ 10^3.

## Sample

Input:
```
3
1 2 10
2 3 20
5 15 25
```
Output:
```
450
3
```
(The costs are 900 at city 1, 550 at city 2 and 450 at city 3.)

## Answer

[solution.cpp](solution.cpp) — Root the tree at city 1 and let sub[v] be the total number of delicacies stored in v's subtree. cost(1) = Σ_i a_i · dist(i, 1) is computed directly from root distances. Moving the party from a city p across a road of length w to a child v brings the sub[v] delicacies in v's subtree w minutes closer and pushes all remaining totalA − sub[v] delicacies w minutes further away, so

cost(v) = cost(p) + (totalA − 2 · sub[v]) · w.

One pass in parent-before-child order therefore yields every city's cost in O(N) overall, and a final scan keeps the minimum, breaking ties towards the smaller city index. Both traversals are iterative, so a chain of 10^5 cities is safe. All values fit in int64: totalA ≤ 10^8 and distances are below 10^10, so costs stay under ~10^18.

Testing: the sample matches exactly; 600 randomised trees (N ≤ 40, random w and a) match a brute-force all-pairs computation on both the minimum cost and the smallest attaining city; edge cases pass (N = 1, a star, a chain, an exact tie resolved to the smaller index); a chain and a random tree with N = 10^5 each run in well under 1 s.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
