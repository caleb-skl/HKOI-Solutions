# M1601 Valentine Day of Week

Source: [HKOI Online Judge — M1601](https://judge.hkoi.org/task/M1601) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

"This year's Valentine's Day is a Sunday." Given a year Y (1–10000), output the day of the week of 14 February in year Y, using the Gregorian leap rule (divisible by 400, or by 4 but not 100). The reference year is named only by Sample 1: 2016 → Sunday (matching the real calendar); 2017 → Tuesday.

## Answer

[solution.cpp](solution.cpp). Accumulate 365 + isLeap(y) for each year crossed from 2016, modulo 7. Verified against Python's proleptic-Gregorian datetime for scattered years 1–9999. (The statement's output-format box shows a stray `%d` printf example for a string answer — ignored.)

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
