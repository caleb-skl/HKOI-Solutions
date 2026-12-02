# M25DJ Spread the News

Source: [HKOI Online Judge — M25DJ](https://judge.hkoi.org/task/M25DJ) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

A friendship network on N people (2 ≤ N ≤ 3×10⁵) forms a tree. Person 1 initially knows a piece of news. Each second, every informed person may send a direct message to one friend; the message takes that second, and a person who just learned the news can start sending from the next second. Find the minimum number of seconds until everyone knows.

Samples: the 4-node tree 1–2, 1–3, 2–4 → 2; a given 11-node tree → 4.

## Answer

[solution.cpp](solution.cpp) is the classic telephone-broadcast DP. Root the tree at 1 and let dp[u] be the time to inform u's subtree once u is informed. If u calls its children in some order, the child called j-th finishes at j + dp[child]; sorting children by dp descending minimises the maximum (exchange argument), so dp[u] = max_j (j + dp[child_j]). Computed bottom-up over a BFS order. Verified on both samples and against a BFS over informed-set states (exact telephone-model simulation) on 40 random small trees.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
