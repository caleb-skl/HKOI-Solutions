# M1333 Binary Apple Tree

Source: [HKOI Online Judge — M1333](https://judge.hkoi.org/task/M1333) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

A tree with N nodes (root is 1) has Z apples on each branch (edge). Preserve exactly Q branches so as to maximise the total number of apples on the preserved branches. Input: N and Q (2 ≤ N ≤ 100, 1 ≤ Q ≤ N−1), then N−1 lines X Y Z (Z ≤ 30000). Output the maximum total.

The statement never says in words that the preserved branches must form a connected subtree containing the root — it only hints "don't forget to preserve tree's root". The sample forces that reading (the classic Timus 1018 setup):

```
5 2
1 3 1
1 4 10
2 3 20
3 5 20
```

Output: `21`. The two 20-apple branches (2–3 and 3–5) total 40 but hang below branch 1–3; keeping both without 1–3 would disconnect them from the root. The best connected choices are {1–3, 3–5} and {1–3, 2–3}, each 21.

## Answer

[solution.cpp](solution.cpp). Tree knapsack DP rooted at 1: dp[u][k] = the maximum apples inside u's subtree when k preserved edges are used there and u itself is kept, so the kept part stays connected upward. Children are merged one at a time; taking t edges from a child's side also spends the connecting edge itself (t + 1 in total, including the t = 0 case of taking just the connecting edge). The answer is dp[1][Q]. The DP does not rely on the tree being binary. Validated against brute force over all edge subsets (checking root-connectivity) on 200 random small trees (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
