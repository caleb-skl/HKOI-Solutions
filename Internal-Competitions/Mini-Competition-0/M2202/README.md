# M2202 Poodle

Source: [HKOI Online Judge — M2202](https://judge.hkoi.org/task/M2202) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Puddles 1..N hold a_i ladles; walking between neighbours takes 1 s; a puddle collected at time t refills at t + 2. Starting at puddle 1, maximise the total collected in exactly T seconds. N ≤ 10⁵, T ≤ 10⁶.

Samples: `4 2 / 2 4 3 3` → 9; with T = 3 → 13 (puddle 2 refills just in time on the way back).

## Answer

[solution.cpp](solution.cpp). In a walk that never stays still, every arrival collects (the previous visit to that puddle is at least 2 steps back), and staying is dominated by bouncing to a neighbour. By an exchange argument an optimal walk travels monotonically to one adjacent pair and bounces there: with prefix sums, the answer is the max over pairs (i, i+1) of pref[i+1] + ⌈(T−i)/2⌉·a_i + ⌊(T−i)/2⌋·a_{i+1}. For N = 1 the walker stays and collects every 2 s. Verified against exhaustive walk search (staying allowed) on small cases; both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
