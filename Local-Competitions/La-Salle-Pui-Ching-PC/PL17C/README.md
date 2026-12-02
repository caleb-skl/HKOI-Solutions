# PL17C — Cheering

Source: La Salle–Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL17C). Time limit 1.000 s, memory 256 MB. (The problem statement is © La Salle-Pui Ching Programming Challenge.) The group list gives this task the stale title "Number of Divisors (2006 P.C.)"; the page title is "Cheering" and governs.

## Problem

Given one uppercase string (length ≤ 100), let A be the number of occurrences of "LSC" as a substring and B the number of occurrences of "PCMS". Output "LSC" if A > B, "PCMS" if A < B, and "Tie" if A = B.

## Answer

`solution.cpp` (C++20): scan and count both patterns. Neither pattern has a proper border, so occurrences cannot overlap themselves and the plain scan counts every occurrence.

## Verification

All four samples reproduced (LSC, PCMS, Tie, Tie).
