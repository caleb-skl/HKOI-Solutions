# M2624 Water Cups

Source: [HKOI Online Judge — M2624](https://judge.hkoi.org/task/M2624) · Time limit: 2.000 s · Memory limit: 256 MB

## Problem

N cups form a rooted tree with cup 1 at the root; cup i (i ≥ 2) is joined to its parent Pi by a pipe that is either blocked or unblocked (initially all unblocked). When water is poured into a cup u, it behaves as follows, repeatedly: if u has a child v that is not yet full whose pipe is unblocked, the water flows into the smallest-numbered such v (and continues there); otherwise cup u itself fills, and the water stops flowing into u. So the cups fill in a depth-first post-order: always descending to the smallest-numbered reachable unfilled child, filling a cup only after everything below it. Cups cut off by blocked pipes never fill.

Two operation types are processed in order:
- Type 1 (U, K): a hypothetical query — if water were poured into cup U until U is full, which cup would be the K-th to become full? Queries change nothing.
- Type 2 (V): toggle the pipe between cup V and its parent. Toggles are persistent.

## Input

First line: N, Q. Second line: the N−1 parents P2 … PN. Then Q operations, each `1 U K` or `2 V`.

## Output

One line per type-1 operation: the K-th cup to become full.

## Samples

Input:
```
7 5
1 1 2 2 3 3
1 1 4
2 2
1 1 2
2 5
1 2 2
```
Output:
```
6
7
2
```

(The pour order from cup 1 is [4, 5, 2, 6, 7, 3, 1]; after pipe 1–2 is blocked it is [6, 7, 3, 1]; the last query pours into cup 2 with pipes 1–2 and 2–5 blocked, giving the order [4, 2].)

Input:
```
10 8
1 1 3 2 5 2 4 2 3
2 2
2 4
1 1 1
2 5
2 4
1 3 2
2 2
1 1 4
```
Output:
```
10
4
8
```

## Constraints

2 ≤ N ≤ 10^6; 1 ≤ Q ≤ 10^6; 1 ≤ Pi < i; K does not exceed the number of cups that fill when pouring into U.

Subtasks: (1) 6 pts, N, Q ≤ 1000 and Pi = i − 1; (2) 8 pts, N, Q ≤ 1000; (3) 11 pts, N, Q ≤ 2×10^5, all operations type 1; (4) 17 pts, N, Q ≤ 2×10^5 and K = 1 for every type-1 operation; (5) 29 pts, N, Q ≤ 2×10^5 and U = 1 for every type-1 operation; (6) 20 pts, N, Q ≤ 2×10^5; (7) 9 pts, no additional constraints.

## Answer

[solution.py](solution.py) — Maintain sz[v], the size of v's pour order (its subtree pruned at blocked pipes). A type-1 query descends from U, skipping whole child subtrees whose sz is less than K, until it lands on the K-th cup in post-order. A type-2 toggle adds or removes sz[V] from every ancestor of V, stopping at the first blocked pipe above (a change cannot cross a blocked pipe). Both operations cost O(depth) plus the children scanned. Verified on both samples and against a direct simulation of the pouring process on 200 random trees with mixed operations (4,000 operations). This reference implementation is linear in the tree depth per operation, so it suits the smaller and medium subtasks; the largest ones would need a balanced binary-lifting or link-cut structure.

Note: the first automated reading of this page described a different filling process (and internally inconsistent samples). The version above is from a careful re-read: the statement's own worked examples give the pour orders [4, 5, 2, 6, 7, 3, 1] and [6, 7, 3, 1], and both sample tests match it exactly.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
