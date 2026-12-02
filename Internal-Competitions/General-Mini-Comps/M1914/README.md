# M1914 Nuclear Fusionist

Source: [HKOI Online Judge — M1914](https://judge.hkoi.org/task/M1914) · Standard I/O task (no language restriction). Time limit 1.000 s, memory 256 MB.

## Problem

Alice is given N atoms; the i-th atom contains P_i protons, with P_1 < P_2 < … < P_N. She chooses a positive integer K, clones each of the N atoms, and fuses K extra protons into each clone, so the cloned atoms have P_i + K protons. There are now 2N atoms in total. Let M be the number of distinct proton counts among them. Alice wants to minimise M, and among all K achieving that, to choose the smallest K.

Input: N on the first line; P_1..P_N on the second line. Output: K and M on the first line; the M distinct proton counts in ascending order on the second line.

Constraints: 1 ≤ N ≤ 1000; 1 ≤ P_i ≤ 10^9.

## Samples

Input:
```
3
1 2 3
```
Output:
```
1 4
1 2 3 4
```
(K = 1 gives clones {2, 3, 4}, union {1, 2, 3, 4}, M = 4.)

Input:
```
4
1 3 4 6
```
Output:
```
2 6
1 3 4 5 6 8
```
(K = 2 gives clones {3, 5, 6, 8}, union {1, 3, 4, 5, 6, 8}, M = 6. K = 3 also gives M = 6, so the smaller K is chosen.)

## Note on versions

The judge page rotates between two different problems under this task ID. This solution implements the cloning version above (variant B), which was the live version when the statement was last researched (2026-11-29) and is the one the displayed samples belong to. Another version (variant A) was also observed: repeatedly fuse two atoms with equal proton counts into a single atom with the summed count until no fusion is possible, and report the number of fusion steps, the number of distinct types, and the final type/count list. It is not implemented here — notably, the samples displayed on its page are the cloning version's samples and contradict it (e.g. with input 1 2 3 no fusion is possible at all, yet the displayed output claims one step).

## Answer

[solution.cpp](solution.cpp) — A clone coincides with an existing atom exactly when P_i + K is again one of the P values, so

M = 2N − #{i : P_i + K ∈ P} = 2N − #{pairs (i, j) : P_j − P_i = K}.

Minimising M means maximising the number of pairs whose difference equals K. Only a difference that actually occurs can beat M = 2N (which every non-difference K gives), so count all O(N^2) pairwise differences in a hash map, take the most frequent difference — smallest first on ties — and merge the two sorted lists P and P + K to print the union. The special case N = 1 has no pairs, so every K gives M = 2 and the tie rule yields K = 1. All arithmetic is int64 (P_i + K can reach 2×10^9). O(N^2) time, O(N^2) worst-case map space.

Testing: both samples match exactly; 600 randomised small cases (N ≤ 10, values ≤ 30) plus directed cases (N = 1, N = 2, an arithmetic progression, all differences tied, repeated differences) match a brute force that tries every K from 1 to 60 and computes M and the union directly from the definition — K, M and the full union list compared exactly, zero mismatches; 64-bit boundary cases near P_i = 10^9 pass; a random N = 1000 instance solves in well under a second.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
