# NP2202 — 解密 (decode)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2202). Time limit 1.000 s, memory 512 MB. File I/O: read from decode.in, write to decode.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

k ≤ 10⁵ queries, each giving n, d, e (the input order is n, d, e; only the product e·d matters). Find positive integers p ≤ q with p·q = n and e·d = (p − 1)(q − 1) + 1, or print NO. Here n ≤ 10¹⁸, and m = n − e·d + 2 is guaranteed to satisfy 1 ≤ m ≤ 10⁹.

Sample: 10 queries → 2 385, NO, NO, NO, 11 78, 3 241, 2 286, NO, NO, 6 88.

## Answer

`solution.cpp` (C++17). Expanding (p − 1)(q − 1) = e·d − 1 gives p + q = n − e·d + 2 = m, so p and q are the roots of t² − m·t + n = 0. The discriminant D = m² − 4n (computed in `__int128`) must be a non-negative perfect square; then p = (m − √D)/2, q = (m + √D)/2, verified directly against p·q = n and p ≥ 1. (The parity condition is automatic: D ≡ m² (mod 2) forces √D ≡ m (mod 2).) O(1) per query.

## Verification

All 10 sample queries reproduce. 60 random queries (half constructed to be solvable, half arbitrary) against brute-force factor search: 0 mismatches.
