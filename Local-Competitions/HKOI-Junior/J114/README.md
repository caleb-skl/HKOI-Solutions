# J114 Pyramid

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J114). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given 2H − 1 heights a_i, turn the row into a pyramid — heights rising by 1 to a central peak P ≥ H − 1, then falling by 1 — at minimum cost, where changing a square costs 1 (regardless of how much it changes). Output the minimum cost and, among cheapest pyramids, the highest peak.

## Answer

The cost is the number of positions that differ from the target pyramid (the sample decides this reading: its answer 3 counts differing positions, where the sum of absolute differences would be 6). Position i at distance d_i from the centre already matches peak P iff P = a_i + d_i, so the best peak is the most frequent value of a_i + d_i among those ≥ H − 1, with frequency ties broken toward the larger peak; the cost is (2H − 1) minus that frequency.

Validation: the sample reproduces, and 150 random small rows agree with a brute-force scan over all candidate peaks. Nothing was submitted to the judge; solutions are written and tested locally only.
