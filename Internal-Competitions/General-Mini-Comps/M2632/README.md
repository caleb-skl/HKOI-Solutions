# M2632 Sightseeing Attractions

Source: [HKOI Online Judge — M2632](https://judge.hkoi.org/task/M2632) · Time limit: 1.000 s · Memory limit: 512 MB

## Problem

There are N attractions and K friends; friend j wants to visit the set Sj of attractions. An itinerary is a permutation P of 1..N. It is valid if at every stop i, the attraction Pi completes at least one friend's set: some j with Pi ∈ Sj and Sj ⊆ {P1, …, Pi}. Implement `bool sightseeing(int N, int K, vector<vector<int>> S)` (C++20, file `sightseeing.cpp`): return true iff a valid itinerary exists, in which case first call `construct_itinerary(P)` exactly once with a valid P; otherwise return false and make no such call. The function is called exactly once per run.

For example, with S = [[1,2,3,4],[4],[1,3,5],[2,3],[1,2,3,4,5],[3]], the itinerary [3, 2, 4, 1, 5] is valid (the stops complete S6, S4, S2, S1, then S3 and S5), while [3, 2, 4, 5, 1] is not (attraction 5 at stop 4 completes no set).

## Sample grader

Input: N K, then K lines each starting with |Sj| followed by the elements of Sj in increasing order. Output: `Yes` and the constructed itinerary, or `No`.

## Samples

Input:
```
5 6
4 1 2 3 4
1 4
3 1 3 5
2 2 3
5 1 2 3 4 5
1 3
```
Output:
```
Yes
3 2 4 1 5
```

Input:
```
5 6
1 1
1 2
1 3
2 1 2
2 1 3
2 2 4
```
Output:
```
No
```

## Constraints

1 ≤ N, K ≤ 10^6; 1 ≤ |Sj| ≤ N; Σ|Sj| ≤ 10^6.

Subtasks: (1) 14 pts, |Sj| = j for each j; (2) 12 pts, N ≤ 8, K ≤ 100; (3) 22 pts, N ≤ 3000, Σ|Sj| ≤ 3000; (4) 14 pts, N, K ≤ 10^5, |Sj| ≤ 4; (5) 23 pts, N ≤ 2×10^5, Σ|Sj| ≤ 4×10^5; (6) 15 pts, no additional constraints.

## Answer

[solution.cpp](solution.cpp) — Greedy: repeatedly visit any attraction that is the sole unvisited member of some set. Such an attraction stays available until visited, and if the greedy gets stuck with visited set X, then in any valid itinerary the first attraction outside X would complete a set whose other members all lie in X — i.e. it would have been available — a contradiction. So the greedy decides the instance correctly in O(Σ|Sj|). Verified on both samples and against brute-force permutation search on 300 random small instances (every produced itinerary also validated).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
