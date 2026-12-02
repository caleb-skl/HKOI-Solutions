# M0933 Sharing

Source: [HKOI Online Judge — M0933](https://judge.hkoi.org/task/M0933) · Standard I/O · Time limit 2.000 s · Memory limit 256 MB.

## Problem

There are N people, each good at exactly one set of skills. M ask-pairs X Z are given: if X asks Z to share knowledge, X and Z must be good at different sets. Each person is asked by at most one other person. Print the minimum total number of different sets needed — the chromatic number of the graph formed by the pairs. (1 ≤ N ≤ 200,000.)

Sample: N = 10 with the 9 pairs of a binary tree → `2`.

## Answer

[solution.cpp](solution.cpp). The "asked by at most one" condition gives every vertex in-degree at most 1, so every component has at most as many edges as vertices — each component is a tree or unicyclic, and its chromatic number is at most 3. The answer is 1 if there are no pairs, 2 if every component is bipartite (trees and even cycles), and 3 exactly when some component contains an odd cycle; a BFS 2-colouring decides. Verified against brute-force chromatic numbers on 60 random pseudoforests (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
