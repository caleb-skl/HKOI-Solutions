# M2554 Playing Cards

Source: [HKOI Online Judge — M2554](https://judge.hkoi.org/task/M2554) · Time limit: 1.500 s · Memory limit: 256 MB · C++20 only (function task; template zip provided)

## Problem

N cards in a row carry numbers A_0 … A_{N−1}. For a query [l, r], consider the cards l … r in order; you may put any of them onto a stack (in that order) or skip them. Placing a card with number x on top of a card with number y scores +1 if x > y, −1 if x < y, and 0 if x = y (placing the first card scores 0). Equivalently: choose any subsequence of A[l..r]; the score is the sum over consecutive chosen pairs of sign(next − previous). Implement

```cpp
int[] playing_cards(int N, int[] A, int Q, int[] L, int[] R);
```

(called once) returning the maximum score for each of the Q independent queries.

## Sample grader

Input: N Q; the A line; then Q lines L_j R_j. Output: the returned answers, one per line.

## Samples

Input:
```
8 3
2 6 5 1 3 4 7 8
0 7
1 3
1 6
```
Output:
```
4
0
3
```
(Query 0: 2 → 6 → 1 → 3 → 4 → 7 → 8 scores +1 −1 +1 +1 +1 +1 = 4. Query 1: take nothing. Query 2: 1 → 3 → 4 → 7 scores 3.)

Input:
```
7 2
1 2 2 3 1 2 3
0 6
1 5
```
Output:
```
3
1
```
(Query 0: taking everything scores +1 +0 +1 −1 +1 +1 = 3.)

## Constraints

1 ≤ N, Q ≤ 2×10^5; 1 ≤ A_i ≤ 10^9. Subtasks: (1) 9 pts: N, Q ≤ 10, A_i ≤ 3; (2) 14 pts: N ≤ 1000, Q ≤ 10, A_i ≤ 1000; (3) 17 pts: Q ≤ 10, A_i ≤ 2×10^5; (4) 15 pts: A alternates up/down starting with an increase; (5) 24 pts: at most 10 indices i have A_i < A_{i+1}; (6) 21 pts: no additional constraints.

## Answer

[solution.cpp](solution.cpp) — per query, a DP over the cards of the interval: dp[i] (best score of a subsequence ending exactly at card i) equals max(0, best dp[j] + 1 over A[j] < A[i], best dp[j] over A[j] = A[i], best dp[j] − 1 over A[j] > A[i]), evaluated with Fenwick prefix/suffix maxima over the interval's compressed values plus a per-value best array: O(len log len) per query. This covers the Q ≤ 10 subtasks (40 points) and moderate query loads; answering 2×10^5 arbitrary long queries within the limit would need a faster offline method. A `#ifdef LOCAL_TEST` main implements the sample-grader format. Verified on both samples and against exhaustive subsequence enumeration on random small arrays.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
