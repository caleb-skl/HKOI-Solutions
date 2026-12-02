# M2301 Staggered Dinner

Source: [HKOI Online Judge — M2301](https://judge.hkoi.org/task/M2301) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

N non-overlapping chronological intervals (N ≤ 200, minute precision) must each be extended (containment), keeping the first start and the last end fixed and the order non-overlapping, so as to maximise the length of the shortest interval. Output any optimal assignment in the same `HH:MM - HH:MM` format.

Samples: 19:00–20:00 / 21:08–21:24 / 22:00–22:46 → shortest length 75; 19:01–19:02 / 19:03–19:04 → 1.

## Answer

[solution.cpp](solution.cpp). Binary search the target length L; feasibility is a forward greedy — start each wave as early as possible and end it as early as allowed (b_i = max(T_i, a_i + L), a_{i+1} = b_i), which never hurts later waves. Feasible iff every start stays ≤ its original start and the last wave can end exactly at the fixed closing time. Verified against exhaustive search on tiny spans; both samples' optima reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
