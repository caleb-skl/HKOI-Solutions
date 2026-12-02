# J164 Candy Factory

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J164). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Robot i hired for t ≥ 1 integral hours produces P_i + t·S_i candies. With a total budget of M hours over N ≤ 10⁵ robots (M ≤ 10⁹), maximise the total production.

## Answer

Write v_i = P_i + S_i for a robot's first hour; every further hour on robot i yields S_i, so in an optimal plan all extra hours go to a used robot with maximum S. Fix that designated robot r with rate s = S_r: the total equals M·s + (v_r − s) + Σ(v_i − s) over the other used robots, so the best companions are the eligible robots (S_i ≤ s — any faster robot would take over the max role) with the largest positive v_i − s, at most M − 1 of them. Sweeping r in ascending S order while maintaining Fenwick trees (count and sum) over compressed v_i of all robots with S_i ≤ s evaluates every candidate in O(log N), including the capped case via an order-statistics lookup of the largest values.

Validation: both samples reproduce, and 200 random small cases agree with a DP over robots and hours. Nothing was submitted to the judge; solutions are written and tested locally only.
