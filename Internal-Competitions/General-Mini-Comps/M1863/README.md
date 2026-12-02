# M1863 Osu!

Source: [HKOI Online Judge — M1863](https://judge.hkoi.org/task/M1863) · Standard I/O, 2.0 s, 256 MB.

## Problem

Charlie trains for a two-part map. A training plan is a pair (S, T). Choosing plan j for part A and plan k for part B, the total number of plays needed is S_j × S_k + T_j + T_k, and Charlie wants the minimum. Initially part A has one plan (A, 0) and part B has one plan (B, 0). Process N ≤ 5×10^5 operations online: type 1 adds a new plan (S, T), 1 ≤ S, T ≤ 10^9, to part A or part B; type 2 asks for the current minimum.

## Sample

```
9 10 3
1 B 2 2
2
1 A 2 5
1 B 1 4
2
1 A 1 7
2
1 A 3 2
2
-> 22 11 10 9
```

(the four answers are 10×2+0+2, 2×1+5+4, 1×3+7+0, 3×1+2+4 for the best plan pairs at those moments.)

## Answer

[solution.cpp](solution.cpp) — Every pair of plans is completed at the moment its later plan is inserted, so a running minimum suffices. When a plan (S, T) is added to one side, its best partner on the other side minimises S_other × S + T_other — the minimum of a set of lines (slope S_other, intercept T_other) evaluated at x = S. Two Li Chao trees over the compressed S coordinates (one per side) support insert-line and query in O(log N); the candidate value plus T updates the answer. The answer fits in 64 bits (≤ 10^18 + 2×10^9). Verified against the sample and a naive all-pairs recomputation on 450 random operation sequences.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
