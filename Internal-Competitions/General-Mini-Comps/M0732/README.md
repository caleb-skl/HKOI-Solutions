# M0732 Audiophobia

Source: [HKOI Online Judge — M0732](https://judge.hkoi.org/task/M0732) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

C crossings (≤ 100) are joined by S streets (≤ 1000), each with a noise level d. For each of Q queries (≤ 10000), print the minimum possible value of the loudest street on a path between the two crossings — the level you must be able to tolerate — or the line `no path` if they are disconnected. Input: C S Q, then S lines c1 c2 d, then Q lines c1 c2. (The statement's "numbered from 1 to Q" is a typo for 1 to C.)

Samples: the 7-crossing map from the statement with queries 1 7 / 2 6 / 6 2 → `80`, `60`, `60`; a sparser map with queries 7 5 / 1 7 / 2 4 → `40`, `no path`, `80`.

## Answer

[solution.cpp](solution.cpp). The classic minimax-path problem: the bottleneck value of the best path equals the maximum edge on the path inside a minimum spanning forest, and with C ≤ 100 all pairs come from one Floyd–Warshall pass with min/max relaxation (keeping the cheapest of any parallel streets). Verified against a per-query bottleneck Dijkstra on 60 random graphs (0 mismatches); both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
