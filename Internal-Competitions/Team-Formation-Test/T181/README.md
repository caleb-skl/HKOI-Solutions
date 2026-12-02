# T181 Pig's CD

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T181). Standard stdin/stdout task. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A CD has N songs; song i has a score S_i and a time T_i. A playlist is a contiguous interval [l, r], its value is gcd(S_l, …, S_r), and its total time is T_l + … + T_r. For each of Q queries x, output the sum of the total times of all playlists whose value is exactly x (0 if there are none). Constraints: N, Q ≤ 10^5; S_i, T_i ≤ 10^9. No modulo is stated, and at the extremes the answer can exceed 64 bits, so answers are accumulated in `__int128` and printed in decimal.

## Answer

For a fixed right endpoint r, the gcds of all intervals ending at r take only O(log S) distinct values. Sweep r from 1 to N, maintaining the standard compressed list of (gcd g, count of left endpoints l with gcd(S_l..S_r) = g, sum of prefix times PT[l−1] over those l), where PT is the prefix-sum array of T. An interval [l, r] has time PT[r] − PT[l−1], so each group contributes count · PT[r] − Σ PT[l−1] to the answer for its gcd. Merging the previous list with S_r (taking gcds and combining equal values) keeps the list short, giving an overall O((N + Q) log S) algorithm; queries are answered from a hash map of accumulated values.

Validation: both samples reproduce exactly (sample 1: 43, 44, 60, 0, 0, 24, 0, 0; sample 2: 220000), and 300 randomised small cases match a brute-force enumeration of all intervals. Nothing was submitted to the judge; solutions are written and tested locally only.
