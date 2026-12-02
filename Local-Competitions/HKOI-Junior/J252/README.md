# J252 Dual-Election

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J252). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N ≤ 10⁵ voters each vote for two distinct candidates out of M ≤ 2×10⁵. Choose two winners maximising the number of voters who voted for at least one of them; output any optimal pair.

## Answer

For a pair (a, b) the satisfied count is cnt[a] + cnt[b] − pairCount(a, b). For a fixed a, an optimal partner either shares a vote with a (only its vote-neighbours can have a nonzero pair term) or is one of the two highest-count candidates overall (pair term zero and count maximal). Evaluating exactly those candidate pairs, with pair counts in a hash map, is exact and runs in O(N + M).

Validation: the samples produce optimal pairs, and 200 random small elections match brute force over all pairs. Nothing was submitted to the judge; solutions are written and tested locally only.
