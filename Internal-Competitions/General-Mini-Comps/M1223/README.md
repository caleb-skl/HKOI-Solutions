# M1223 Lucky Path

Source: [HKOI Online Judge — M1223](https://judge.hkoi.org/task/M1223) · Standard I/O · Time limit 3.000 s · Memory limit 256 MB.

## Problem

N intersections (numbered 0 to N−1) and M bidirectional roads with lengths w_i. Find the shortest walk from 0 to N−1 that uses exactly K edges; vertices and edges may be repeated. Output the shortest length, or −1 if no such walk exists.

Input order: the first line is **N K M** (note K before M), then M lines x_i y_i w_i. (2 ≤ N ≤ 2000, 1 ≤ K ≤ 2000, 1 ≤ M ≤ 30,000, 1 ≤ w_i ≤ 30,000.)

Sample input:

```
3 4 2
0 1 5
1 2 3
```

Sample output: `14` — the walk 0–1–2–1–2 costs 5 + 3 + 3 + 3.

## Answer

[solution.cpp](solution.cpp). DP over the number of edges used: dist[v] = the shortest walk from 0 to v using exactly the current number of edges, relaxed over all roads K times (at most 2000 × 2 × 30,000 = 1.2×10^8 relaxations). The answer is dist[N−1] after exactly K steps, or −1 if it stayed infinite. Validated against Dijkstra on the expanded (vertex, edges-used) state graph on 200 random small graphs (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
