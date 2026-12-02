# PL16F — Anniversaries

Source: La Salle–Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL16F). Time limit 1.000 s, memory 64 MB. (The problem statement is © La Salle-Pui Ching Programming Challenge.) The group list title "Lucky Number (2006 P.C.)" is stale; the page title is "Anniversaries" and governs.

## Problem

Today is Day 2048, exactly 2048 days after Day 0 (a given date between 1 Jan 1950 and 13 Jan 2011). Count the days in [1, 2048] that are special: an anniversary of Day 0 (same month and day in a later year), a multiple of 100 (Day 100n), Alice's birthday, or Bob's birthday — a day where several coincide counts once. Birthdays are given as DD/MM.

## Answer

`solution.cpp` (C++20): iterate the 2048 actual calendar dates after Day 0 (civil-date conversion) and test the four conditions. Iterating real dates settles the one rule the statement leaves unstated: a 29 February birthday (or a 29 February Day 0 anniversary) simply does not occur in a non-leap year — Sample 2's answer 26 forces exactly this reading (a 28 Feb / 1 Mar substitute would give 30).

## Verification

Both samples reproduced (35 and 26), and 150 random instances match a brute-force count using Python's datetime (including cases with a 29/02 birthday).
