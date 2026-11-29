# M2343 The Chessmaster's Challenge

Source: [HKOI Online Judge — M2343](https://judge.hkoi.org/task/M2343) · Standard I/O task (no language restriction): read from file `chessmasters.in`, write to file `chessmasters.out`. Time limit 1.000 s, memory 256 MB.

## Problem

There are N checkpoints 1..N; checkpoint i has entropy E_i and multiplier V_i. A piece starts at checkpoint 1. Alice and Bob alternate moves (Alice first); a move takes the piece from checkpoint l to any checkpoint r > l and scores (E_l + E_{l+1} + … + E_r) × V_r for the player who moved. The game ends when the piece arrives at checkpoint N. Both players play to maximise (own total score − opponent's total score). Output `Alice x` or `Bob x`, where x is the winner's margin under optimal play, or `Draw` if the margin is 0.

Constraints: 2 ≤ N ≤ 10^5; |E_i|, |V_i| ≤ 10^6. (Some subtasks add properties: all E_i > 0, V strictly increasing, or V strictly decreasing — the solution needs none of them.)

## Sample

Input:
```
5
3 2 -7 -9 1
6 -7 -5 3 0
```
Output:
```
Alice 10
```
(Alice moves 1→3, scoring (3+2−7)×(−5) = 10; Bob moves 3→5, scoring (−7−9+1)×0 = 0.)

Input:
```
5
4 -2 -7 8 10
1 -8 2 -6 -1
```
Output:
```
Draw
```

## Answer

[solution.cpp](solution.cpp) — Let P be the prefix sums of E (P_0 = 0) and f(i) the best (player to move − opponent) score difference from the state "piece at checkpoint i", with f(N) = 0. A move i→r gains (P_r − P_{i−1})·V_r and hands state r to the opponent, so

f(i) = max over r > i of [ (P_r·V_r − f(r)) − P_{i−1}·V_r ].

For fixed r this is a line in x = P_{i−1} with slope −V_r and intercept P_r·V_r − f(r). Processing i = N−1 down to 1 inserts lines in decreasing r order; every query point is itself a prefix sum, so a Li Chao tree over the coordinate-compressed prefix sums answers each query in O(log N), giving O(N log N) overall. All arithmetic is int64: |P| ≤ 10^11 and every line evaluation stays within about 4×10^17. The sign of f(1) decides the output.

Testing: both samples match exactly; 800 randomised cases with N ≤ 9 (600 with values in [−10, 10], 200 with full-range values up to 10^6) match a brute-force minimax exactly; a random N = 10^5 instance runs in ~0.07 s on a throttled VM.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
