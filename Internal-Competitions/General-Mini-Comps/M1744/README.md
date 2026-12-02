# M1744 Binary Search Tree

Source: [HKOI Online Judge — M1744](https://judge.hkoi.org/task/M1744) · Standard I/O, 1.0 s, 256 MB.

## Problem

Insert distinct integers a_1, …, a_N into a binary search tree in order (each new value walks down from the root, going left when smaller and right when larger, until it becomes a new leaf). For each a_i, in input order, output the values of its left and right children in the final tree, or 0 for a missing child. Constraints: 1 ≤ N ≤ 10^6, 1 ≤ a_i ≤ 10^9, all distinct.

## Samples

```
8 / 3 8 7 4 5 1 6 2 ->
1 8 / 7 0 / 4 0 / 0 5 / 0 6 / 0 2 / 0 0 / 0 0
10 / 351 948 257 785 629 527 269 994 818 309 ->
257 948 / 785 994 / 0 269 / 629 818 / 527 0 / 0 0 / 0 309 / 0 0 / 0 0 / 0 0
```

## Answer

[solution.cpp](solution.cpp) — Naive insertion is O(N²) on sorted input. The insertion-built BST is exactly the Cartesian tree of the values in ascending order (the inorder sequence) with heap priority given by insertion index — earlier insertions sit higher. Sorting plus the standard O(N) stack construction builds it in O(N log N), and the children in this tree are precisely the BST children. Verified against both samples and against naive insertion on 300 random permutations.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
