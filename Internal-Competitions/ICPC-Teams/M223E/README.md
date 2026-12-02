# M223E Easy Task

Source: [HKOI Online Judge — M223E](https://judge.hkoi.org/task/M223E) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Given a binary string s of length N (1 ≤ N ≤ 2×10⁵), one operation chooses 3 consecutive characters and sorts them. Find the minimum number of operations that sorts the whole string (all 0s, then all 1s).

Sample: 00101101 → 2.

## Answer

[solution.cpp](solution.cpp). Sorting a window right-aligns its 1s, so on the set of 1-positions an operation is a jump (one token moves 2 steps right over an empty cell), a single slide (one token moves 1 step), or a double slide (two adjacent tokens each move 1 step). With the misplaced 1s at a_1 < … < a_k and the misplaced 0s at b_1 < … < b_k, the total displacement needed is EMD = Σ (b_i − a_i), and if S1 operations are single slides the total count is exactly (EMD + S1)/2. Jumps and double slides preserve the number E of 1s sitting on even positions while a single slide changes it by exactly one, so S1 ≥ |E* − E| where E* is the number of even positions in the target's 1-region; that bound is always attainable (it has the same parity as EMD), giving the answer (EMD + |E* − E|)/2. The formula was verified against exhaustive BFS for every binary string of length up to 12 and random strings up to length 15 before being filed. Edge case: for N < 3 no operation exists and the only unsorted string is "10"; the statement specifies no output for it, and the solution prints −1 there.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
