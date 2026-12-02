# M1954 Propagation

Source: [HKOI Online Judge — M1954](https://judge.hkoi.org/task/M1954) · Standard I/O with file I/O (`propagation.in` / `propagation.out`), 1.000 s, 256 MB. The statement page was identical on every load during research.

## Problem

A company has N groups 0…N−1 in a tree: group 0 is the root, and group i (i ≥ 1) sits directly under group p_i (p_i < i). Group i has a_i people. A message started by a group reaches the groups exactly one level below after one minute, two levels below after two minutes, and so on. There are Q queries, answered **online**: with ans_0 = 0, the i-th query gives y_i and t_i, sets x_i = (y_i + ans_{i−1}) mod N, and asks for the total number of people in groups in x_i's subtree at depth exactly depth(x_i) + t_i. N, Q ≤ 2×10^5, a_i ≤ 10^9.

## Sample

Input:

```
5 3
1 4 9 16 25
0 1 2 3
1 2
4 2
2 3
```

Output:

```
16
9
25
```

(The x values are 1, 0, 1: from group 1, the groups two levels below hold 16 people; from group 0, two levels below holds 9; from group 1, three levels below holds 25.)

A second sample on the task page (15 groups) gives 21, 10, 3, 0, 20.

## Answer

[solution.cpp](solution.cpp) — An Euler tour of the tree turns every subtree into a contiguous interval [tin, tout]. Nodes are grouped by depth; within a depth, nodes are sorted by tin and their a-values prefix-summed. A query for (x, t) looks at depth depth(x) + t and takes the prefix-sum difference over the tin range of x's subtree — two binary searches, O(log N) per query, O(N log N) overall. Answers fit in 64 bits (at most N · 10^9 ≈ 2×10^14). Verified on both samples and against a brute-force descendant walk on random small trees.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
