# NP2011 — 儒略日 (Julian Day)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2011). Time limit 1.000 s, memory 256 MB. File I/O: read from julian.in, write to julian.out. (The problem statement is © China Computer Federation.)

## Problem

For each query, convert a non-negative integer Julian day r (days elapsed since noon on 1 Jan 4713 BC) into a calendar date. Dates up to 4 Oct 1582 follow the Julian calendar (leap year iff the year is a multiple of 4, proleptically, with no year 0 — BC years 1, 5, 9, … are leap); 5–14 Oct 1582 do not exist; from 15 Oct 1582 the Gregorian calendar and its leap rule apply. AD dates print as `Day Month Year`, BC dates as `Day Month Year BC`.

## Answer

`solution.cpp` (C++17). Astronomical year numbering (year 0 = 1 BC) makes the Julian leap rule simply year ≡ 0 (mod 4). The conversion uses March-based era arithmetic: a 4-year era (1461 days) for the Julian part and Hinnant's 400-year era algorithm for the Gregorian part, anchored at JDN 2451545 = 1 Jan 2000. The reform boundary is JDN 2299160 = 4 Oct 1582 (last Julian day) and JDN 2299161 = 15 Oct 1582 (first Gregorian day) — verified by weekday (15 Oct 1582 was a Friday) and against Python's proleptic-Gregorian ordinals; the often-quoted 2299160 for 15 Oct is off by one.

## Verification

Both samples reproduce. Additionally: a day-by-day simulation of the Julian calendar matches for the first 150,000 days; the reform neighbourhood (3, 4, 15, 16 Oct 1582) is exact; and 900 Gregorian-range values match Python's `datetime` arithmetic.
