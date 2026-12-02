# T062 Tappy World

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T062). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N ≤ 1,000,000 columns start at height 0. M ≤ 100,000 operations each add D (−10,000 ≤ D ≤ 10,000, negative means sink) to every column in a range X..Y. Output the final height of each column, one per line. Time limit 1 s, memory 64 MB.

Sample: operations (3, 8, +2) and (2, 5, −4) on 9 columns give 0, −4, −2, −2, −2, 2, 2, 2, 0.

## Answer

A difference array: add D at the left end of the range and subtract it just past the right end (the range endpoints are normalised with min/max, as the statement does not promise X ≤ Y), then print prefix sums. Nothing was submitted to the judge; solutions are written and tested locally only.
