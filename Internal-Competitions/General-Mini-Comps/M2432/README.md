# M2432 Travelling Merchant

Source: [HKOI Online Judge — M2432](https://judge.hkoi.org/task/M2432) · Time limit: 1.000 s · Memory limit: 256 MB · C++20 only (function task; template zip provided). The judge page carries a "Data Problem" banner: submission is disabled until further notice.

## Problem

Byteland is a tree of N cities rooted at the capital 0. Every other city i+1 has one item with resale profit A_i and a parent P_i joined by an edge of weight W_i. A merchant starts at some leaf and walks to the capital along the unique path, buying items on the way. Carrying X items across an edge of weight W costs a tax of max(0, X − L) · W, where L is a tax-free limit. Implement

```cpp
void init(int N, int L, int[] A, int[] P, int[] W);
std::variant<bool, long long> query(int K);
```

For a query K: if there exists a leaf whose root path holds fewer than K items, return false. Otherwise, for each leaf the merchant buys exactly K items on its path so as to maximise his own net profit; return the minimum of these maximised profits over all leaves.

## Sample grader

Input: N L; the A line; the P line; the W line; Q; the line of Q query values K_j. Output: Q lines, each `nil` (for false) or the profit.

## Samples

Input:
```
7 7
100 7 4 100 8 10
0 0 2 1 3 3
0 0 0 0 0 0
2
3 2
```
Output:
```
nil
15
```
(Leaf 4's path holds only 2 items, so K = 3 is impossible. For K = 2 the leaves give 200, 15 and 17; the minimum is 15.)

Input:
```
8 1
20 20 30 30 100 5 30
0 1 2 3 4 3 6
2 0 20 1000 0 0 0
7
1 2 3 4 5 4 6
```
Output:
```
30
48
66
74
-848
74
nil
```
(For K = 5 the merchant from leaf 5 must buy everything on his path and pay the 1000-weight edge's tax, netting −848 — the minimum over leaves.)

## Constraints

2 ≤ N ≤ 10^5; 0 ≤ L ≤ N; 1 ≤ A_i ≤ 10^9; 0 ≤ P_i ≤ i; 0 ≤ W_i ≤ 10^6; 1 ≤ Q ≤ 10^5; 1 ≤ K ≤ N−1. Subtasks: (1) 7 pts: N ≤ 100, the tree is a path, L = N; (2) 13 pts: N ≤ 100, path; (3) 20 pts: N ≤ 1000; (4) 16 pts: Q = 1, L = N; (5) 25 pts: L = N; (6) 19 pts: no additional constraints.

## Answer

[solution.cpp](solution.cpp) — For a fixed leaf, count each item by its rank from the leaf: the tax terms telescope, so the item at node v taken as the k-th item contributes A_v if k ≤ L and A_v − distW(v) otherwise, where distW(v) is the total edge weight from v to the root. Each leaf's best profit for every K is therefore a knapsack-style DP along its root path (nodes processed leaf-upward); init() precomputes, for every K, the minimum of these values over all leaves, and query(K) is O(1) (false iff some leaf's path has fewer than K items). The precomputation costs the sum over leaves of depth², so it is comfortable for small and medium trees (including the N ≤ 100 subtasks) but not for adversarial large ones. A `#ifdef LOCAL_TEST` main implements the sample-grader format. Verified on both samples and against subset enumeration on random small trees.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under Creative Commons Attribution-ShareAlike 4.0 International licence.*
