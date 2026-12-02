# M1953 Sightseeing Trail

Source: [HKOI Online Judge — M1953](https://judge.hkoi.org/task/M1953) · Standard I/O with file I/O (`trail.in` / `trail.out`). The judge serves **three versions** of this statement on different loads. The sample is only consistent with version C, which is also the version seen on the last loads, so **version C is what this solution implements**; versions A/B describe a different problem (sketched below).

## Problem (version C)

There are N attractions in a row; attraction i offers a stamp of type a_i, worth a_i points, but each distinct type is counted only once per walk. A *quest* (l, r, v) pays v bonus points to a tourist whose walk covers every attraction from l to r. Process Q operations (N, Q ≤ 10^5; a_i, v ≤ C ≤ 10^9):

1. `1 l r v` — add a quest (l, r, v);
2. `2 l r v` — delete that quest (guaranteed present);
3. `3 x y` — change the stamp type of attraction x to y;
4. `4 l r` — output the total points for walking from l to r: the sum of the distinct stamp values in a[l..r], plus v for every active quest with [l_q, r_q] ⊆ [l, r].

## Sample

Input:

```
5 7
1 3 5 3 2
4 2 4
3 4 4
4 2 4
1 1 2 3
4 1 5
2 1 2 3
4 1 5
```

Output:

```
8
12
18
15
```

(Walk 2–4 collects types {3, 5} = 8; after changing attraction 4 to type 4 it is {3, 4, 5} = 12; walking 1–5 collects {1, 2, 3, 4, 5} = 15 plus the quest (1, 2, 3) for 18; after deleting the quest, 15. The statement's own explanation prints "= 18" for the last line — an arithmetic typo in the statement; the output 15 is correct.)

## Answer

[solution.cpp](solution.cpp) — Both halves of the query are offline dynamic 2D prefix sums, answered by CDQ divide and conquer over time (2.000 s limit; N = Q = 10^5 mixed operations run in ~0.5 s).

- **Distinct values.** Position i contributes a_i to a query (l, r) iff prev[i] < l ≤ i ≤ r, where prev[i] is the previous occurrence of the same value. A point update to position x rewrites O(1) points in this (position, prev) plane: x's own entry, its old successor's entry (whose prev jumps over x) and its new successor's entry. Per-value ordered sets of positions supply the neighbours. The query becomes G(r, l−1) − G(l−1, l−1) over points (i, prev[i]).
- **Quests.** Adding/deleting a quest is a point (l_q, r_q) of weight ±v; the query is the rectangle l_q ≥ l, r_q ≤ r, i.e. H(N, r) − H(l−1, r) over points (l_q, r_q).

Verified on the sample and against a naive simulation on random operation sequences.

## The other versions

Versions A and B (theme-park wording, 1.000 s) instead define a quest (x, y, z) as a triple of stamp *types*: a walk scores 1 point per quest whose three types all appear in the walked interval, on top of the distinct-type sum. The shared sample contradicts that reading (the third answer would be 15 + 1 = 16, not 18), so those versions are recorded here but not implemented. Version A was seen on only the first of nine loads and additionally allows N, Q ≤ 2×10^5.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
