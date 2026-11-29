# N1511 - 程序自動分析 (Program Auto-Analysis)

Source: HKOI Judge — NOI 2015 (External Competitions / NOI). Time limit 2.000 s; memory limit 512 MB.

## Problem

There are variables x_1, x_2, … with unknown values. Each test case gives n conditions, each of the form x_i = x_j or x_i ≠ x_j (given as `i j e` with e = 1 for equality, e = 0 for inequality; indices can reach 10^9). Decide whether values can be assigned so that all conditions hold at once. Output `YES` or `NO` per test case. Up to 10 test cases; n up to 100,000.

## Samples

Input `2 / 2 / 1 2 1 / 1 2 0 / 2 / 1 2 1 / 2 1 1` → `NO`, `YES`. A second sample (equalities chaining 1=2=3, and 1=2=3=4 with 1≠4) → `YES`, `NO`.

## Answer

See `solution.py`: compress the indices, union all equality conditions in a disjoint-set union, then check that no inequality condition has both ends in one class. Verified on both samples.

---
Statement summary based on the HKOI Judge task page. Copyright China Computer Federation.
