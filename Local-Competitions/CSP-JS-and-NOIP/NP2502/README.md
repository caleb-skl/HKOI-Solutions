# NP2502 — 座位 (seat)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2502). CSP-J 2025. Time limit 1.000 s, memory 512 MB. File I/O: read from seat.in, write to seat.out. (The problem statement is © China Computer Federation.)

## Problem

n × m pupils (1 ≤ n, m ≤ 10) with distinct scores are seated by score, highest first, in a snake order down the columns: column 1 from row 1 to row n, column 2 from row n back to row 1, column 3 from row 1 again, and so on. Given all scores with a_1 being 小 R's, output 小 R's seat as "column row".

## Answer

`solution.cpp` (C++20): 小 R's rank is k = 1 + #{i : a_i > a_1}. Then column c = (k−1)/n + 1 and offset p = (k−1) mod n give row p + 1 for odd columns and n − p for even columns.

## Verification

All three samples reproduced (1 2; 2 2; 3 1).
