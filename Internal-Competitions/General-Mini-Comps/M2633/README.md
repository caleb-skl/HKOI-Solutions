# M2633 Marathon

Source: [HKOI Online Judge — M2633](https://judge.hkoi.org/task/M2633) · Time limit: 2.000 s · Memory limit: 512 MB

## Problem

A tree has N cities (0..N−1) and N−1 roads; road i joins Ui and Vi with length Wi. Each road is light or heavy, initially all heavy. Q events follow in order: type 1 toggles road Xi; type 2 asks, for city Xi, the maximum total length of any path that starts at Xi and uses only light roads (the empty path, of length 0, is allowed). Implement `vector<long long> marathon(int N, int Q, vector<int> U, vector<int> V, vector<int> W, vector<int> T, vector<int> X)` (C++20, file `marathon.cpp`) returning the answers to all type-2 events in order. The function is called exactly once per test case.

## Sample grader

Input: N; then N−1 lines Ui Vi Wi; then Q; then Q lines Ti Xi. Output: one answer per type-2 event, each on its own line.

## Samples

Input:
```
4
0 1 1
0 2 1
2 3 1
7
1 0
1 1
2 0
2 2
2 3
1 0
2 2
```
Output:
```
1
2
0
1
```

Input:
```
7
6 3 2
2 5 4
3 0 4
6 4 4
6 2 5
3 1 4
14
1 4
1 0
1 1
1 5
1 3
2 4
1 2
1 1
2 6
2 3
1 1
2 4
1 5
2 6
```
Output:
```
13
6
7
13
9
```

## Constraints

1 ≤ N, Q ≤ 2×10^5; 1 ≤ Wi ≤ 10^9; the roads form a tree; at least one type-2 event occurs.

Subtasks: (1) 11 pts, N, Q ≤ 5000; (2) 12 pts, N ≤ 10^5, the tree is a line (road i joins i and i+1) and each road is toggled at most once; (3) 14 pts, the tree is a line; (4) 18 pts, N ≤ 10^5 and all type-1 events precede all type-2 events; (5) 21 pts, N ≤ 10^5 and each road is toggled at most once; (6) 24 pts, no additional constraints.

## Answer

[solution.cpp](solution.cpp) — The farthest node from x in a tree is an endpoint of its component's diameter, so each query reduces to maintaining light-component diameters under toggles. Solved offline: every road's light intervals are placed on a segment tree over time, and a DFS over that tree maintains the forest with a rollback DSU whose components carry their diameter endpoints (merged by comparing the four candidate pairs with LCA distances on the static tree). Verified on both samples and against direct simulation on 200 random small instances.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
