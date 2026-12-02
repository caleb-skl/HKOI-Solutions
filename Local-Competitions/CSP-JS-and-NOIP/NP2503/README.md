# NP2503 — 異或和 (xor)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2503). CSP-J 2025. Time limit 1.000 s, memory 512 MB. File I/O: read from xor.in, write to xor.out. (The problem statement is © China Computer Federation.)

## Problem

Given an array a_1..a_n (n ≤ 5×10^5, 0 ≤ a_i < 2^20) and k < 2^20, find the maximum number of pairwise-disjoint subarrays each having XOR exactly k.

## Answer

`solution.cpp` (C++20). With prefix XORs P (P_0 = 0), subarray (l, r] has XOR P_r ⊕ P_l. Greedy by earliest right end (the interval-scheduling argument): scan r = 1..n, and whenever P_r ⊕ k has occurred at some index in [lastEnd, r), take that interval and set lastEnd = r. A flat array latestPos[v] = largest index with prefix value v makes each step O(1).

## Verification

All three samples reproduced (2, 2, 1). Random small arrays match a brute-force maximum over sets of disjoint intervals.
