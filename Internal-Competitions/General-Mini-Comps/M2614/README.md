
# M2614 Sushi Merging

Source: [HKOI Online Judge — M2614](https://judge.hkoi.org/task/M2614) · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There are N sushi types, with Ci dishes of type i on a conveyor belt; dishes may be taken from the belt in any order at any time. The table holds at most M dishes at every moment. Every dish starts at level 0, and a level-k dish has tastiness 2^k. At any time you may (a) take one dish from the belt onto the table, or (b) merge two dishes of the same type and the same level k on the table into one dish of that type at level k+1. Maximise the total tastiness of the dishes finally on the table.

## Input

The first line contains N and M. The second line contains N integers C1 … CN.

## Output

One integer: the maximum possible total tastiness.

## Samples

Input:
```
2 2
3 3
```
Output:
```
3
```

Input:
```
3 3
6 2 1
```
Output:
```
7
```

## Constraints

1 ≤ N ≤ 10^5; 1 ≤ M ≤ 10^14; 1 ≤ Ci ≤ 10^9.

Subtasks: (1) 7 pts, C1 + … + CN ≤ M; (2) 12 pts, N = 1, C1 ≤ 100; (3) 26 pts, N = 1 and C1 is a power of 2; (4) 22 pts, every Ci is a power of 2; (5) 33 pts, no additional constraints.

## Answer

[solution.py](solution.py) — Merging preserves total tastiness, so the answer equals the maximum number of dishes that can be taken. If type i ends up with ti taken dishes, eager merging leaves popcount(ti) dishes of that type on the table; think of building the vector t by unit increments, where the table size is D(s) = Σ popcount(si) for the partial vector s. A take is possible exactly when the current D is at most M−1, so t is feasible iff the increments can be ordered with D(s) ≤ M−1 at every proper prefix. The minimum possible peak of D has the closed form max( D(t) − max over i of (popcount(ti) − popcount(ti − 1)), max over ℓ ≥ 0 of (count of i with ti ≥ 2^ℓ, plus ℓ − 1) ) — the first term is the penultimate state, the second is the moment the last type crosses a power of two. (Both the formula and the resulting feasibility test were verified against exhaustive search on all small vectors.) The solution greedily assigns each type the largest feasible ti under the two resulting constraints — at most M−ℓ types may reach 2^ℓ, and the popcount budget Σ popcount(ti) − max δ ≤ M−1 — trying three orderings of the types. Verified on both samples and against a breadth-first search of the actual take/merge process on about 730 random small instances.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
