# M0623 Constructing BST

Source: [HKOI Online Judge — M0623](https://judge.hkoi.org/task/M0623) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Find a permutation of 1..N (1 ≤ N ≤ 100000, 1 ≤ H ≤ 30) whose successive-insertion binary search tree has height at most H (empty tree height 0). Among all such permutations print the one "where smaller numbers come first" — read here as the lexicographically smallest, the reading the statement's worked example supports: for N = 4, H = 3 the wanted sequence is `1 3 2 4`, not `2 1 4 3` or `3 2 1 4`. If no permutation works (exactly when N > 2^H − 1), print 0. The page has no sample tests; the N = 4 example in the text is the only check.

## Answer

[solution.cpp](solution.cpp). The tree built from any prefix is a BST whose empty child slots are intervals (lo, hi) of unused keys with a remaining height budget b; a slot can hold its keys iff their count is at most cap(b) = 2^b − 1. Placing x in a slot splits it into two slots of budget b − 1, so x is feasible in the slot iff both sides fit in cap(b − 1), making the smallest feasible key in a slot max(lo + 1, hi − 1 − cap(b − 1)). Slots are independent, so repeatedly taking the smallest candidate over all slots (priority queue) and splitting gives the lexicographically smallest valid permutation in O(N log N). Verified against brute force over all permutations for every N ≤ 7 and H ≤ 4 (0 mismatches), against the statement's `1 3 2 4` example, and on N = 100000, H = 17, where the output was checked to be a genuine permutation whose insertion tree has height ≤ 17.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
