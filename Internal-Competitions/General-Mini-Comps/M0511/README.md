# M0511 Competition II

Source: [HKOI Online Judge — M0511](https://judge.hkoi.org/task/M0511) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Two teams A and B of N students each (1 ≤ N ≤ 5000, AQs positive integers ≤ 30,000) play N rounds; every student plays exactly once. The higher AQ wins the round and $1 from the other team; equal AQs tie. Team B's student in each round is fixed and known; assign team A's students to rounds to maximise the net amount won by A (wins − losses; may be negative). Print that maximum.

Samples: A = 100 120 140 vs B = 140 120 100 → `1`; A = 70 90 110 vs B = 140 120 100 → `-1`.

## Answer

[solution.cpp](solution.cpp). Only the multiset of B matters, so sort both teams. Play B from **strongest to weakest**: an optimal play then always answers with A's weakest or strongest remaining student (Tian Ji exchange argument), giving an O(N²) DP over (taken from the bottom, taken from the top) with transitions +1/0/−1 per round. Processing B weakest-first instead would be wrong — against the weakest B the optimal answer can be a middle A ("just strong enough", e.g. 120 against 100 in sample 1), which an end-pointer state cannot express. Verified against brute-force permutation search on 60 random instances with N ≤ 7; both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
