# J150 Enumeration

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J150). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

For the given N (1 ≤ N ≤ 10), print N lines of N integers: the first integer of the first line is 1, the first integer of each subsequent line equals the last integer of the line above, and each further integer in a line is 4 more than the one on its left. (The last value printed is (2N − 1)².)

## Answer

Simulate the running value directly: carry it across each row, adding 4 per step.

Validation: the sample (N = 4) reproduces, ending at 49 = 7². Nothing was submitted to the judge; solutions are written and tested locally only.
