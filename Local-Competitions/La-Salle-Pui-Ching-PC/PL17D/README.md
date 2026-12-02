# PL17D — Distribution of Days

Source: La Salle–Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL17D). Time limit 1.000 s, memory 256 MB. (The problem statement is © La Salle-Pui Ching Programming Challenge.) The group list gives this task the stale title "String Algorithm (2006 P.C.)"; the page title is "Distribution of Days" and governs.

## Problem

Answer Q ≤ 5000 queries (S, E, M, D): over all years S…E inclusive (1583 ≤ S ≤ E ≤ 2×10^9), how often does the date D/M fall on each weekday (Sunday…Saturday)? The Gregorian leap rule (leap iff multiple of 400, or multiple of 4 but not of 100) is assumed for all years; 29 February counts only in leap years.

## Answer

`solution.cpp` (C++20). The Gregorian calendar repeats every 400 years (146097 days = 20871 whole weeks exactly), so a date's weekday depends only on the year mod 400. For each of the 366 valid dates, the solution precomputes weekday prefix counts over one 400-year cycle (years 2000–2399, skipping 29 Feb in non-leap years); each query is then full cycles × cycle totals plus a remainder of under 400 years read off the prefixes. Weekdays use the days-from-civil formula (1 Jan 2000 = Saturday anchors the offset). Precomputation is 366 × 400 weekday evaluations; each query costs O(7).

## Verification

All three samples reproduced, including the 19-year birthday distribution from the statement (3 3 2 3 2 3 3), 15 Aug 2017 = Tuesday, 29 Feb 2020 = Saturday, and the large-range rows of Sample 3. Random queries with years in 1583–9999 match Python's proleptic-Gregorian `datetime` exactly.
