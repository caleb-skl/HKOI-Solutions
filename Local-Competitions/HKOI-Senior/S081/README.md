# S081 — Black Day

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S081). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A custom calendar: M months with lengths D_i, weeks of W days, leap years (divisible by L) adding D_Leap days to month M_Leap. A Black Day is a month's 13th day falling on the unlucky weekday, which is given implicitly by a reference date. For the years A..B, output the maximum number of Black Days in a year and all years attaining it.

## Answer

`solution.cpp` (C++20). A 13th is a Black Day iff its absolute day number is congruent mod W to the reference date's. Absolute days use daysBeforeYear(Y) = (Y−1)·(year length) + ⌊(Y−1)/L⌋·D_Leap plus precomputed month prefixes for leap and non-leap years; months shorter than 13 days have no 13th. Each year is counted in O(M).

## Verification

Both samples reproduced, including the 51-year range 1997–2047 with maximum 3 and its eight attaining years. 120 random small calendars match a day-by-day brute force.
