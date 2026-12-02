# NP2403 — 小木棍 (sticks)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2403). Time limit 1.000 s, memory 512 MB. File I/O: read from sticks.in, write to sticks.out. (The problem statement is © China Computer Federation.)

## Problem

Digits on a seven-segment display cost: 0=6, 1=2, 2=5, 3=5, 4=4, 5=5, 6=6, 7=3, 8=7, 9=6 sticks. For each of T ≤ 50 cases, given n ≤ 10⁵ sticks, find the smallest positive integer (no leading zero) using exactly n sticks, or output −1 if none exists.

Sample: n = 1, 2, 3, 6, 18 → −1, 1, 7, 6, 208.

## Answer

`solution.cpp` (C++17). n = 1 is impossible (cheapest digit costs 2). Otherwise the smallest numeric value has the fewest digits first: a digit costs at most 7, so the minimum length is L = ⌈n/7⌉, and it is always attainable for n ≥ 2 (every cost 2..7 occurs among the digits 1–9 for the first position, and among all digits later). Then build the answer greedily left to right: at each position take the smallest digit (first position from 1) such that the remaining sticks lie in [2·left, 7·left] for the left remaining positions — sound and complete because every total in that range is a sum of `left` digit costs (each cost in [2, 7] is realised).

## Verification

Sample reproduces exactly (−1, 1, 7, 6, 208). All n = 1..30 checked against a DP brute force minimising (length, lexicographic): 0 mismatches.
