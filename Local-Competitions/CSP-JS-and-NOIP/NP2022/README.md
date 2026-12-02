# NP2022 — 字符串匹配 (String Matching)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2022). Time limit 1.000 s, memory 512 MB. File I/O: read from string.in, write to string.out. (The problem statement is © China Computer Federation.)

## Problem

For each of T ≤ 5 strings S (|S| ≤ 2²⁰, lowercase), count the splits S = (AB)^i C with A, B, C nonempty and i ≥ 1 such that F(A) ≤ F(C), where F(X) is the number of letters occurring an odd number of times in X.

Note: the statement's introductory list of forms prints "S = ABCBC" for the second form, which contradicts the formal definition S = (AB)^i C given immediately below it (and followed by the printed sample enumeration). This solution implements the formal (AB)^i C definition.

## Answer

`solution.cpp` (C++17). A split is determined by (a, b, i); with L = a + b the string condition depends only on (L, i): the prefix of length iL must be L-periodic, which by the Z-function is iL ≤ L + Z[L]; also iL ≤ n − 1 so C is nonempty. For fixed (L, i), C is the suffix starting at iL, F(C) comes from prefix parity masks, and the admissible a ∈ [1, L−1] are counted with a popcount-class prefix table cntLE[K][j] = #{a ≤ j : F(S[0..a)) ≤ K}. The answer fits in 64 bits.

## Verification

All sample outputs reproduce — sample 1 (8, 9, 16, including the printed 8-way enumeration) and sample 2 (156, 138, 138, 147, 194). Checked against brute-force enumeration on 120 random short strings — 0 mismatches.
