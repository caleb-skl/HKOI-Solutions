# NP1941 日期 (Date)

Source: CSP-JS-and-NOIP group, NP1941. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1941 — file I/O: `date.in` / `date.out`. Limits: 1 s, 256 MB. The page notes unofficial test data.

## Problem

Given a string `MM-DD` whose four digits may not form a real date, print the minimum number of digit positions that must be changed (each to any digit) so that the result is a valid date. February is fixed at 28 days; the other months have their usual lengths.

Samples: `03-32` → 1, `02-39` → 1, `67-89` → 2.

## Answer

Enumerate all valid dates (12 months × up to 31 days, 365 candidates), format each as `MM-DD`, and take the minimum Hamming distance to the input string over the four digit positions.

Verification: all three samples reproduce.
