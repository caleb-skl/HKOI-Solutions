# M2353 King's Conquest

Source: [HKOI Online Judge — M2353](https://judge.hkoi.org/task/M2353) · Function task (C++17 only): implement `init(N, R, D)` and `update_info(x, r, d)`, each returning an `int64`. `init` is called once; `update_info` sets kingdom x (0-indexed) to (r, d) — persistently — and is called Q times. Time limit 1.000 s, memory 256 MB.

## Problem

There are N kingdoms. Conquering kingdom i requires current resources of at least D_i, and afterwards the resources change by −D_i + R_i. The kingdoms may be conquered in any order. `init` and each `update_info` must return the minimum initial resources needed to conquer all kingdoms in some order, for the current values of R and D.

Constraints: 1 ≤ N ≤ 10⁵, 0 ≤ Q ≤ 10⁵, 0 ≤ R_i, D_i, r_i, d_i ≤ 10⁵. Answers can exceed 32 bits, hence the `int64` return.

## Sample

```
init(3, [4, 2, 3], [2, 5, 3]) = 3    (order 2, 0, 1)
update_info(2, 6, 1)          = 1
update_info(1, 20, 2)         = 1
```

(Grader input: N; N lines R_i D_i; Q; Q lines x r d. Output: the Q+1 answers.)

## Answer

[solution.cpp](solution.cpp) — For a fixed order, fold each kingdom into a segment pair (s, m) = (total change, minimum initial resources): a single kingdom is (R_i − D_i, D_i), and concatenating A before B gives s = s_A + s_B, m = max(m_A, m_B − s_A). This combine is associative, so a whole order folds into one pair whose m is the answer.

The optimal static order, verified exhaustively against all permutations for small N (see below), is: first the "positive" kingdoms with R_i ≥ D_i, sorted by D_i ascending; then the "negative" ones with R_i < D_i, sorted by R_i **descending**. The adjacent-swap argument: a positive kingdom never belongs after a negative one; among positives the smaller D_i goes first; and among negatives a, b, the order a, b needs max(D_a, D_a + D_b − R_a), which is at most the swapped value whenever R_a ≥ R_b (since D_a + D_b − R_b ≥ D_a follows from D_b ≥ R_b). Note the negative key is R_i itself — equivalently D_i plus the change R_i − D_i. (Sorting negatives by D_i + R_i descending instead is *not* optimal: kingdoms (R, D) = (3, 4) and (2, 7) give 9 in that order but 8 in the order above.)

For the dynamic problem the kingdoms are kept in a treap keyed by (class, key, tie-break, index) — positives keyed by D_i ascending, negatives by R_i descending — with every subtree augmented by its folded (sum, need) pair. `init` inserts all N kingdoms in O(N log N); `update_info` erases and reinserts the one changed node in O(log N) expected; the answer is the root's need.

Testing: the statement sample (3, then 1, then 1); the static ordering rule verified against the minimum over all permutations on all multisets of kingdoms with values in 0..3 and N ≤ 7 (245,156 instances) plus 300,000 random full-range instances with N ≤ 8 — no mismatches; the dynamic structure checked against a re-sort-and-rescan reference (and all-permutations brute force for N ≤ 8) over ~37,800 random init/update snapshots — no mismatches; N = 10⁵ with Q = 10⁵ random updates runs in ~0.6 s on a throttled VM.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
