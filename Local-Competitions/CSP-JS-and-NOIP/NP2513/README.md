# NP2513 — 諧音替換 (replace)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2513). Time limit 1.000 s, memory 2048 MB. File I/O: read from replace.in, write to replace.out. (The problem statement is © China Computer Federation.)

## Problem

Given n pairs (s_i1, s_i2) of equal-length strings, a replacement of a string picks an occurrence of some s_i1 in it and swaps in s_i2. For each of q queries (t_j1, t_j2), count the (position, pair index) combinations whose replacement of t_j1 gives exactly t_j2 (duplicate pairs count separately). n, q ≤ 2×10^5; total pair length and total query length each ≤ 5×10^6.

## Answer

`solution.cpp` (C++20). Pairs are stored in a hash map keyed by (hash(s_i1), hash(s_i2)) with multiplicities (two mod primes). For a query (A, B) with |A| ≠ |B| the answer is 0. Otherwise, with L and R the first and last positions where A and B differ, a valid replacement window must cover [L, R]; for each distinct pair length len, the window start ranges over [R−len+1, L], and each candidate is checked in O(1) with rolling hashes.

## Verification

Both samples reproduced (2, 0 and 0, 0, 0, 0), and 200 random small instances over a two-letter alphabet match a brute-force enumeration of all (position, pair) replacements.
