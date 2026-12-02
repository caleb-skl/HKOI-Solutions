# NP2002 — 直播獲獎 (Live Award)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2002). Time limit 1.000 s, memory 256 MB. File I/O: read from live.in, write to live.out. (The problem statement is © China Computer Federation.)

## Problem

Scores (each between 0 and 600) are revealed one by one, n ≤ 10⁵ in total, with award rate w (1 ≤ w ≤ 99). After the p-th score, the planned number of winners is max(1, ⌊p·w%⌋); output the live cut-off after each reveal, i.e. the lowest score among the top that many scores so far.

## Answer

`solution.cpp` (C++17). Scores have a tiny range, so a Fenwick tree over the 601 possible values maintains the frequency of scores seen. The planned count uses integer arithmetic only, k = max(1, p·w/100) — the statement explicitly warns that floating point can mis-round cases like 5 × 60%. The cut-off is the k-th largest score, found as the (p − k + 1)-th smallest via the Fenwick tree's order statistics.

## Verification

Both inline samples reproduce exactly. Checked against a naive sort-based simulation on 300 random tests — 0 mismatches.
