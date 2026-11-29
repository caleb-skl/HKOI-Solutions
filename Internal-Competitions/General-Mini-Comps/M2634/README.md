# M2634 Paint and Guess

Source: [HKOI Online Judge — M2634](https://judge.hkoi.org/task/M2634) · Time limit: 1.000 s · Memory limit: 512 MB

## Problem

N soldiers labelled 0..N−1 stand in a line in a hidden order; the hidden permutation P gives Pi = the position (0-based) of soldier i. Implement `vector<int> guess(int N)` (C++20, file `paint.cpp`), which may call `int paint(vector<bool> C)`: Ci = true paints soldier i black, false white, and the call returns the number of teams, where a team is a maximal run of consecutive soldiers (in position order) of the same colour. All paint calls must be non-adaptive (the colourings are fixed before any call is made). At most 20,000 paint calls per guess call; guess is called at most 10 times per run.

The returned P need not equal the hidden one exactly: it is correct iff for every colouring, the number of teams it induces equals the number of teams of the true P — equivalently, iff it has the same set of adjacent (consecutive-position) soldier pairs. Scoring depends on K, the maximum number of paint calls over all guess calls: K ≤ 1415 scores 100, then decreasing bands (logarithmic formulas on the task page), K in (10000, 20000] scores 15, and K > 20000 or a wrong answer scores 0.

## Sample grader

Input: N, then the hidden P. Output: the returned array, then a line `Number of queries: K`.

## Samples

Input:
```
3
1 2 0
```
Output:
```
1 2 0
Number of queries: 2
```

## Constraints

1 ≤ N ≤ 200; P is a permutation of 0..N−1. No subtask table (scoring is by the query count K as described above).

## Answer

[solution.cpp](solution.cpp) — The team count of a colouring equals 1 + the number of adjacent pairs it separates, so paint(C) − 1 is the cut size of C in the hidden path graph. Querying all singletons gives every soldier's degree (the last one from the degree sum 2(N−1)), and querying every pair {i, j} within the first N−1 soldiers gives adjacency from cut({i,j}) = deg(i) + deg(j) − 2·[i adjacent to j]; pairs involving soldier N−1 follow from the degrees. The path is then read off directly. All queries are fixed in advance, hence non-adaptive; the count is exactly N(N−1)/2 ≤ 19900, inside the 20,000 limit (score band 15). Verified on the sample (it returns the equivalent answer [1, 0, 2]) and on 200 random permutations up to N = 30, comparing adjacency sets. A group-testing variant (locating each soldier's at most two neighbours by binary splitting) would use far fewer queries and score higher; the pairwise method is archived for its simplicity and certainty.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
