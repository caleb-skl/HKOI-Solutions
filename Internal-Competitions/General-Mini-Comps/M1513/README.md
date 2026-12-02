# M1513 Advanced Optimization Coding

Source: [HKOI Online Judge — M1513](https://judge.hkoi.org/task/M1513) · Standard I/O.

## Problem

N contestants register; contestant i states a range [L_i, R_i] and will not complain as long as the **total number of accepted contestants** k satisfies L_i ≤ k ≤ R_i. The committee may reject some registrations. Find the maximum possible number of contestants that can be accepted so that no accepted contestant complains — i.e. the maximum k such that at least k intervals contain k. (N ≤ 2×10^6, 1 ≤ L_i ≤ R_i ≤ 10^9.)

⚠️ Caution: an earlier research pass on this task fabricated an entirely different statement (assign each contestant a unique integer p_i ∈ [L_i, R_i]) — a plausible classic problem, but not this one. The fabricated version was caught only because its answer for sample 2 (3) contradicted the page's printed output (2). The statement above was re-read and verified digit by digit in a dedicated second session; both samples check out under it.

## Answer

[solution.cpp](solution.cpp). Sweep k from 1 to N with interval add/remove events (+1 at L_i, −1 at R_i + 1, with R_i clamped to N). The active count c(k) = #{i : L_i ≤ k ≤ R_i} is constant between consecutive event positions, so on each segment [lo, hi] with count c the best feasible k is min(c, hi) whenever that is ≥ lo; the answer is the maximum over all segments (0 if none).

Validated against brute force on 300 random small instances (0 mismatches). Samples: → 3 and → 2.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
