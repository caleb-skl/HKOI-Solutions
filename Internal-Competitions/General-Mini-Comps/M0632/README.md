# M0632 Machine Scheduling

Source: [HKOI Online Judge — M0632](https://judge.hkoi.org/task/M0632) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

A single machine processes N jobs (1 ≤ N ≤ 200); job j takes time Tⱼ and has weight Wⱼ (1 ≤ Tⱼ, Wⱼ ≤ 200). If Fⱼ is job j's completion time, its cost is Wⱼ × Fⱼ. Print the minimum possible total cost Σ WⱼFⱼ over all orderings.

Sample: jobs (T, W) = (3, 6), (2, 7), (9, 8), (4, 5) → `233` (order 2, 1, 4, 3).

## Answer

[solution.cpp](solution.cpp). Smith's rule: an optimal order sorts jobs by increasing ratio Tⱼ/Wⱼ — job j before job k iff Tⱼ·Wₖ ≤ Tₖ·Wⱼ, by the standard adjacent-exchange argument — after which one pass accumulates Σ WⱼFⱼ. Verified against brute force over all permutations on 60 random instances (0 mismatches); the sample reproduces. (The statement's INPUT section calls Wᵢ a "cost"; the description makes clear it is the weight.)

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
