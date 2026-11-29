# M2431 Hyper Pawn

Source: [HKOI Online Judge — M2431](https://judge.hkoi.org/task/M2431) · Time limit: 1.000 s · Memory limit: 256 MB · C++20 only (function task; template zip provided). The judge page carries a "Data Problem" banner: submission is disabled until further notice.

## Problem

On an infinite chessboard, a white pawn starts at (X_0, Y_0) and N−1 black pawns stand at (X_i, Y_i), all at distinct cells. Only the white pawn moves, like a king: one cell in any of the 8 directions per turn. Moving onto a black pawn's cell captures it. The target is the last black pawn's cell (X_{N−1}, Y_{N−1}). Implement

```cpp
pair<int, int> pawn(int N, int[] X, int[] Y);
```

returning first the minimum number of turns to reach the target, and second the maximum number of black pawns that can be captured on such a shortest route (the target pawn itself counts when the white pawn arrives).

## Sample grader

Input: N, then N lines X_i Y_i (the first is the white pawn). Output: the two returned numbers, one per line.

## Samples

Input:
```
5
1 1
4 4
3 1
3 3
6 4
```
Output:
```
5
3
```

Input (the same position with the pawn order reversed):
```
5
6 4
4 4
3 1
3 3
1 1
```
Output:
```
5
3
```

Input:
```
7
1 1
2 2
3 3
4 2
5 3
6 2
7 1
```
Output:
```
6
6
```

## Constraints

2 ≤ N ≤ 2×10^5; 0 ≤ X_i, Y_i ≤ 10^9; all positions distinct. Subtasks: (1) 6 pts: N ≤ 11; (2) 14 pts: N ≤ 20; (3) 23 pts: N ≤ 5000; (4) 21 pts: some optimal route has strictly increasing x-coordinates; (5) 36 pts: no additional constraints.

## Answer

[solution.cpp](solution.cpp) — The minimum number of turns is the Chebyshev distance D. Along the major axis (the axis with the larger displacement) every shortest route advances by exactly 1 per turn, so a black pawn at major coordinate t can only be captured at time t, and only if its minor coordinate lies in the reachable interval at time t (the intersection of the start and target Chebyshev cones). Candidate pawns become events (t, u); consecutive captures need |u − u'| ≤ t − t', equivalently u' − t' ≥ u − t and u' + t' ≤ u + t — a two-dimensional dominance maximum, evaluated group by group (equal t) with a segment tree over u − t whose nodes hold Fenwick trees over u + t. The answer adds 1 for the target pawn. A `#ifdef LOCAL_TEST` main implements the sample-grader format. Verified on all three samples and against exhaustive shortest-path search on random small boards.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under Creative Commons Attribution-ShareAlike 4.0 International licence.*
