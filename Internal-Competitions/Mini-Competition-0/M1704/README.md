# M1704 Outfit Numbers

Source: [HKOI Online Judge — M1704](https://judge.hkoi.org/task/M1704) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

N ≤ 100 people; person i must receive outfit number M_i (birth month) or D_i (birth day), all numbers distinct. Output the lexicographically smallest assignment (one per line), or "Impossible".

Samples: (7, 8, 5, 4, 3, 19) for the six GFRIEND birthdays; an Impossible case.

## Answer

[solution.cpp](solution.cpp). Greedy in order: try each person's smaller free value, keep it iff the remaining people still admit a perfect matching to the remaining values (augmenting-path check over the 31 values), otherwise take the larger; if neither works, Impossible. Verified against exhaustive assignment search on random small cases.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
