# M1743 Tree Recovery II

Source: [HKOI Online Judge — M1743](https://judge.hkoi.org/task/M1743) · Two-mode task, 1.0 s, 256 MB.

## Problem

Alice and Bob play a game with an ordered rooted tree T of N nodes (1 ≤ N ≤ 10^5), determined by its root and the ordered children of each node. In mode A the program receives T (for each node, its children in order; the root is the node with no parent) and outputs a message of '0's and '1's. In mode B the program receives the message and the preorder of T and must output the postorder of T. The score per test case depends on the message length L: 100% for L ≤ 99996, 0% for L > 800000, decaying in between (96% at L = 10^5).

## Samples

Mode A's sample message is explicitly illustrative only. Mode B on the sample tree (root 2; preorder 2 1 5 7 9 10 12 8 11 4 3 6) must output the postorder 5 9 10 8 12 11 7 1 3 4 6 2.

## Answer

[solution.cpp](solution.cpp) — The message is the Dyck (parenthesis) word of a depth-first traversal — '0' when a node is entered, '1' when it is left — with the first '0' and last '1' omitted: 2N − 2 bits. Mode B replays the word with a stack against the preorder to rebuild the children lists, then emits the postorder. This length is essentially forced: the number of ordered trees with a given preorder is the Catalan number C(N−1) ≈ 4^N, so ~2N bits are necessary in the worst case. The encoding scores 100% whenever N ≤ 49999 (all of subtasks 1–4) and about 82% at N = 10^5. Verified by round-tripping 200 random trees through modes A and B, and on the sample tree.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
