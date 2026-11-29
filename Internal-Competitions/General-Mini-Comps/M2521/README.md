# M2521 Construction Plan

Source: [HKOI Online Judge — M2521](https://judge.hkoi.org/task/M2521) · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Cities 1…N (N is the capital) may be joined by roads only where the given symmetric matrix A allows (A[i][i] = 0; roads to the capital are always allowed). The King travels only from lower- to higher-numbered cities; two routes count as different if the sets of visited cities differ. Build a set of roads (a symmetric submatrix C of A) so that the number of distinct routes from city 1 to city N is exactly K, or report that it is impossible.

## Input

First line: N K. Then N binary strings of length N: the matrix A.

## Output

`Impossible`, or `Possible` followed by N binary strings: the matrix C.

## Samples

Input:
```
5 3
01111
10111
11011
11101
11110
```
Output:
```
Possible
01101
10100
11010
00101
10010
```

Input:
```
3 3
011
101
110
```
Output:
```
Impossible
```

Input:
```
5 5
01101
10111
11011
01101
11110
```
Output:
```
Possible
01100
10110
11011
01101
00110
```

## Constraints

2 ≤ N ≤ 2000; 1 ≤ K ≤ 10^18. Subtasks: (1) 13 pts, complete A, N = 64, K ≤ 60; (2) 17 pts, complete A, N = 64, K ≤ 900; (3) 26 pts, complete A, N = 64, K ≤ 10^9; (4) 16 pts, complete A; (5) 28 pts, no additional constraints.

## Answer

[solution.py](solution.py) — In a built graph let f[v] be the number of routes from city 1 to v; f[1] = 1 and f[v] is any subset sum of {f[u] : u < v, A[u][v] allowed} (choose v's incoming roads), while f[N] is a subset sum of all earlier f values since roads into the capital are always allowed. First compute the maximum route count over the full allowed graph by DP; K above it is impossible. Otherwise grow f greedily: maintain R = Σ f so far with the invariant that every value in [0, R] is a subset sum of the f's; for each v pick a large subset sum of its allowed predecessors' f values not exceeding R + 1 (found by absorbing small predecessors — their subset sums cover an interval [0, ρ] — and enumerating subset sums of the few large ones), preserving the invariant. Once R ≥ K, a descending greedy extracts the subset of cities whose roads into the capital give exactly K routes. Verified on all samples (route counts checked by DP) and against brute-force enumeration of all road subsets on 300 random small graphs (1,334 cases: every achievable K constructed and verified, every unachievable K reported impossible).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
