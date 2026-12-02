# NP2501 — 拼數 (number)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2501). CSP-J 2025. Time limit 1.000 s, memory 512 MB. File I/O: read from number.in, write to number.out. (The problem statement is © China Computer Federation.)

## Problem

Given a string s (length ≤ 10^6) of lowercase letters and digits, containing at least one digit 1–9, use any number of its digits, each at most once, in any order, to form a positive integer. Find the largest such integer.

## Answer

`solution.cpp` (C++20): use **all** the digits, sorted in decreasing order. A longer positive integer (with no leading zero — guaranteed possible since a non-zero digit exists) always beats a shorter one, and among arrangements of the same multiset of digits the decreasing order is the largest.

## Verification

Both inline samples reproduced (5 → 5; 290es1q0 → 92100). (Samples 3 and 4 on the page are downloadable files only.)
