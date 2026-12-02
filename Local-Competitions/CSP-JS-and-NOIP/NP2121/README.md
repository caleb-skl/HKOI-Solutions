# NP2121 — 報數 (number)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2121). Time limit 1.000 s, memory 512 MB. File I/O: read from number.in, write to number.out. (The problem statement is © China Computer Federation.)

## Problem

A positive integer x is *unreportable* if and only if there exist positive integers y, z with x = yz and the decimal representation of y containing the digit 7 — i.e. x has a divisor that contains the digit 7 (x itself counts). For each of T queries (T ≤ 2×10⁵, x ≤ 10⁷): if x is unreportable output −1, otherwise output the smallest reportable integer strictly greater than x.

## Answer

`solution.cpp` (C++17). Sieve up to 2×10⁷: compute has7[i] for all i (digit DP by i/10), then for every y containing a 7, mark all multiples of y as bad. A backwards scan precomputes the next good integer for every position, so each query is O(1). The limit 2×10⁷ comfortably covers the next reportable number for any x ≤ 10⁷ — the longest runs of bad numbers are the blocks [7·10^j, 8·10^j), which lie below 10⁷ apart from short runs just above it.

## Verification

Both samples reproduce (8, 36, 80, −1 and 92, 100, 109, −1, 180). Checked against direct divisor enumeration for all x ≤ 3000 — 0 mismatches. The full sieve plus 2×10⁵ queries runs in about 0.4 s.
