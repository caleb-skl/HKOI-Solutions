# M1761 OI Contest

Source: [HKOI Online Judge — M1761](https://judge.hkoi.org/task/M1761) · File I/O (`contest.in` / `contest.out`), 2.5 s, 512 MB.

## Problem

A contest has N participants, M problems, K submissions and length T seconds. Submission i is at time a_i by participant b_i for problem c_i with score d_i. A participant's score for a problem is the maximum over their submissions for it; their total is the sum over problems. At every second, that second's submissions are judged first, then ranks refresh: rank = 1 + number of participants with a strictly higher total. Output each participant's average rank over the T seconds (absolute/relative error 10^-6 tolerated). Bounds: N, K ≤ 5×10^5, T ≤ 10^9, d_i ≤ 100.

## Samples

Three samples on the page; e.g. N=2, K=5, T=4 with submissions (0,1,1,50), (1,2,1,20), (1,2,2,50), (2,1,2,25), (3,1,1,0) gives averages 1.25 and 1.75.

## Answer

[solution.cpp](solution.cpp) — Totals only increase. Participants live in a treap keyed by (total, id) with subtree-uniform lazy tags (rank add V, time advance ΔT, cross term C, composing as C += C₂ + V₁·ΔT₂), so advancing global time is an O(1) root operation and every participant's rank-time integral accumulates exactly (in __int128). For each improving submission (participant's total s → s′): extract the participant, add +1 to the ranks of all participants with totals in [s, s′) — exactly those the participant has just passed — set the participant's new rank to 1 + #{totals > s′}, and reinsert. Non-improving submissions are skipped via a hash map of per-(participant, problem) best scores. Verified against all three samples and 200 random cases against a per-second simulation.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
