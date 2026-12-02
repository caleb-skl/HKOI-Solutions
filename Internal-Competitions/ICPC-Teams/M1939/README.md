# M1939 Deadline Fighter

Source: [HKOI Online Judge — M1939](https://judge.hkoi.org/task/M1939) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams). From 2019 Mini Competition III.

## Problem

N ≤ 30 tasks; task i needs exactly M_i minutes (1 ≤ M_i ≤ 2880), must finish by day D_i ∈ {1, 2}, and at most L_i minutes (1 ≤ L_i ≤ 1440) may be spent on it per day. Output a schedule T_i1, T_i2 or NO. The per-day total capacity of 1440 minutes across all tasks is never stated as a rule — it is implied by the hint ("There are 60 * 24 = 1440 minutes in a day. Mr Tung Cow can use them fully.") and by sample 1, whose day-1 total is exactly 1440; likewise T_i1 + T_i2 = M_i exactly and no work after the deadline are the natural readings of the text.

Samples: (1080, 1, 1440), (360, 2, 200), (1000, 2, 800) → YES with day totals 1440 and 1000; a single task (3, 2, 1) → NO.

## Answer

[solution.cpp](solution.cpp). Day-1 tasks are forced (T_i1 = M_i, requiring M_i ≤ L_i and Σ ≤ 1440). Each day-2 task can put any amount in [max(0, M_i − L_i), min(L_i, M_i)] on day 1, and such integer intervals sum to a contiguous range, so feasibility is the overlap of [Σlo, Σhi] with [ΣM − 1440, day-1 slack]; a greedy fill from lo upward constructs the schedule. Verified on the samples, 150 random small instances against exhaustive assignment search, and 200 full-size instances against an independent interval-criterion reference (schedules themselves validated constraint by constraint).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
