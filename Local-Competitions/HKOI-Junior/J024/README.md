# J024 Statistical Analysis

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J024). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given n ≤ 30,000 positive integers (each ≤ 30,000), output the mean (rounded to 3 decimal places), the median (as an integer when whole, otherwise with 1 decimal place), and the mode (guaranteed to be unique), one per line.

## Answer

Sum for the mean; sort for the median (for even n the two middle values average to either an integer or exactly .5, printed in the required form); count frequencies for the mode.

Validation: both samples reproduce, and 60 random datasets with a unique mode agree with exact-fraction computations. Nothing was submitted to the judge; solutions are written and tested locally only.
