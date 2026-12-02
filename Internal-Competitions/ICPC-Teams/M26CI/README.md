# M26CI I Like Spamming Copypasta

Source: [HKOI Online Judge — M26CI](https://judge.hkoi.org/task/M26CI) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Given a tree on N nodes (1 ≤ N ≤ 3×10⁵), count the permutations p₁…p_N of the nodes such that every prefix p₁…p_k induces a connected subgraph. Output the count modulo **10⁸ + 7 = 100000007** (note: not the usual 10⁹+7; this modulus is prime and larger than N).

Samples: a 5-node tree (edges 1-2, 1-3, 2-4, 2-5) → 28; a 7-node tree (1-2, 2-3, 1-4, 4-5, 1-6, 6-7) → 216.

## Answer

[solution.cpp](solution.cpp). Fix the first node r and root the tree at r: valid orderings starting at r are exactly the heap orderings of the rooted tree, counted by (N−1)! / ∏_{v≠r} sz_v, where sz_v is v's subtree size. Each subtree size is the size of one side of the edge from v towards r, so every edge contributes exactly one factor to the denominator — the size of the component on the far side of the edge from r. Moving the root across an edge whose far side has size s therefore multiplies the count by s/(N−s): compute the count for root 1 from one DFS (subtree sizes + modular inverses), then reroot in O(N) and sum over all roots. Verified against brute-force permutation counting on 120 random trees (n ≤ 8) and against the closed forms for paths (2^{N−1}) and stars (2·(N−1)!).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
