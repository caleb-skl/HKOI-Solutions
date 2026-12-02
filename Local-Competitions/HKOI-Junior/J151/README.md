# J151 Inverse Problem

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J151). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given N and M, output N distinct integers, each in [−2³¹, 2³¹ − 1], summing to M. N can be as large as 500000 and M anywhere in the int32 range; a solution always exists.

## Answer

Reserve two extreme values x + y = M: y = 2³¹ − 1 when M ≥ 0 (then x = M − y ∈ [−2³¹ + 1, 0]) and y = −2³¹ when M < 0 (then x ∈ [0, 2³¹ − 1]); if x would be 0, shift both by 1 so x = ±1. The remaining N − 2 slots are filled with a zero-sum set of distinct small values that avoids x and y: pairs (j, −j), plus — when an odd number of fillers is needed — either the single value 0 (possible since x ≠ 0) or a zero-sum triple (t, t + 1, −(2t + 1)) with t chosen from a few large candidates to avoid x.

Validation: the samples' conditions hold, and randomised tests including N = 500000 and M at both int32 extremes verified the count, distinctness, range and sum of every output. Nothing was submitted to the judge; solutions are written and tested locally only.
