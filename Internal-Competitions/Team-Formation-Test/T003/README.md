# T003 Scheduling Lectures

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T003). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Cover n ≤ 100 topics in order with lectures of length L; topic i takes t_i < L minutes and cannot be split, so each lecture covers a contiguous block of topics totalling at most L. A lecture with free time t has dissatisfaction index 0 if t = 0, −C if 1 ≤ t ≤ 10, and (t − 10)² if t > 10. Output the minimum possible number of lectures, and among schedules achieving it, the minimum total dissatisfaction index.

Sample: n = 6, L = 30, C = 15, all topics 10 minutes → `2 0`.

## Answer

DP over topic prefixes with prefix sums: dp[i] holds the lexicographically smallest (lectures, total DI) for the first i topics, extending the last lecture back over every feasible block.

Validation: the sample reproduces, and 120 random small instances match exhaustive search over all partitions. Nothing was submitted to the judge; solutions are written and tested locally only.
