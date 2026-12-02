# M2103 Social Distancing and Virtual New Year Visits

Source: [HKOI Online Judge — M2103](https://judge.hkoi.org/task/M2103) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Visits change a balance by A_i ≠ 0 in a fixed order. Operations, any number of times: cancel a visit (cost C each), or rearrange the remaining visits into any order (flat cost R per rearrangement). The final sequence must keep every prefix sum ≥ 0 and end with sum > 0. Minimise the total cost, or output −1 if impossible. N ≤ 5×10⁵.

Samples: `2 -6 4` with R = 3, C = 4 → 4; `1 3 -2 -2 4` → 0; `-88 80 38 -168 66 -388` with R = 3, C = 5 → 13.

## Answer

[solution.cpp](solution.cpp). Without rearrangement, the fewest drops come from the classic greedy: scan in order, and whenever the running sum goes negative drop the most negative visit kept so far; if the kept total is exactly 0, drop one more kept negative. With one rearrangement, any kept set with total > 0 can be ordered feasibly (positives first), so drop the largest-|value| negatives until the total is positive. Take the cheaper path. (An earlier paraphrase of this task as an inversion-count cost contradicts Sample 3 — the flat-R reading was confirmed by re-reading the statement; it also has a −1 output the paraphrase missed.) Verified against subset brute force, including impossible cases.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
