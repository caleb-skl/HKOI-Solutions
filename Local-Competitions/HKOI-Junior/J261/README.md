# J261 Cubic Date

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J261). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Four cubes carry digits D1 ≤ D2 ≤ D3 ≤ D4. Display a valid date of the year 2026 in the format MM-DD using the four digits, or report that it is impossible. February 2026 has 28 days.

**Statement/sample note:** the statement text says the cubes cannot be rearranged, but its own samples use the digits as a multiset (1, 1, 2, 3 → 12-31, with 11-23 also listed as acceptable; 0, 2, 2, 9 → 09-22). The program follows the samples: any permutation of the four digits is allowed.

## Answer

Try every distinct permutation of the four digits; check the month (01–12) and the day against the month length. Output the first valid date found, else No.

Validation: all five samples produce valid answers (the first sample's output 11-23 is one of the answers the statement itself lists as acceptable). Nothing was submitted to the judge; solutions are written and tested locally only.
