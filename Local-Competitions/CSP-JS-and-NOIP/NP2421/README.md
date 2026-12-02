# NP2421 — 編輯字符串 (edit)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2421). Time limit 1.000 s, memory 512 MB. File I/O: read from edit.in, write to edit.out. (The problem statement is © China Computer Federation.)

## Problem

Two binary strings s1, s2 of length n ≤ 10⁵ (T ≤ 10 cases). In each string, positions marked t = 0 are fixed and can never take part in a swap; positions marked t = 1 can be swapped adjacently any number of times, so each maximal movable block can be permuted freely while fixed characters stay put. Maximise the number of positions i with s1_i = s2_i after rearranging both strings.

Sample: s1 = 011101, s2 = 111010, t1 = 111010, t2 = 101101 → 4.

## Answer

`solution.cpp` (C++17). Writing the match count as n − ones(s1) − ones(s2) + 2·(positions where both strings have 1), only the overlap of ones needs maximising. Sweep the cells of the common refinement of the two block partitions (fixed positions are singleton blocks). Within a cell of size sz, if string 1's current block has r1 ones left and room1 positions after the cell, it must place a ∈ [max(0, r1 − room1), min(sz, r1)] ones in the cell; likewise b for string 2. Greedy choice: if the two ranges share a value, place a = b = min(hi1, hi2) (match as many as possible immediately); otherwise the side with the lower range places its hi and the other side its lo. O(n) per case.

## Verification

Sample reproduces (4). 150 random small instances (n ≤ 8) against full enumeration of all block permutations of both strings: 0 mismatches.
