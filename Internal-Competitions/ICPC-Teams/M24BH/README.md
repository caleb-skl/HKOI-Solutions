# M24BH Hard Mex Problem

Source: [HKOI Online Judge — M24BH](https://judge.hkoi.org/task/M24BH) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Given an array A of length N (1 ≤ N ≤ 2,000,000; 0 ≤ A_i ≤ N), answer for every prefix i = 1..N: replacing each A_j (j ≤ i) by either A_j or A_j + 1, what is the maximum possible mex of the resulting array? Print the N answers separated by spaces.

Samples: `2 1 0 3 1` → `0 0 3 4 5`; `3 0 1 2 1 3 4 3 2 4` → `0 1 2 4 5 5 6 6 6 6`.

## Answer

[solution.cpp](solution.cpp). Value v can be produced exactly by positions with A_j ∈ {v−1, v}, so mex ≥ m iff values 0..m−1 can be matched to distinct positions. The greedy that serves values in increasing order, always spending the expiring class v−1 first, is optimal for this chain graph; writing b_v = 1 when value v is served from class v itself, value v is servable iff c[v−1] − b_{v−1} ≥ 1 or c[v] ≥ 1 (c = prefix frequencies), and the answer is the first unservable v. That scan is a finite transducer with 6 states (b, min(c_prev, 2)) plus FAIL, so a segment tree storing composed transition functions per interval supports each append as a point update and finds the first failing value in O(log N); a sentinel leaf at N+1 (count 0) guarantees failure, since covering 0..N+1 would need N+2 positions. (An earlier draft of this archive entry used the cumulative condition "first v with C(v) ≤ v", which is false — e.g. [1,1,0,6,1] has C(3) = 4 > 3 yet value 3 has no producer at all; the validator's exact-matching brute force caught it.) Verified on both samples and 300 random small arrays against exact bipartite matching.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
