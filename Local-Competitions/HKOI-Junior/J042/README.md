# J042 Currency Exchange

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J042). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

The A/B exchange rate for each of the next N days is known (the rate is the value of 1 unit of A in B: converting A→B multiplies by the rate, B→A divides, as the statement's worked example shows). Starting with M units of A, converting freely between the two currencies on any days, and ending entirely in A by day N, maximise the final amount of A. Print it rounded to 2 decimal places.

## Answer

All-in conversion is never worse than partial, so track the best achievable holdings in each currency: A′ = max(A, B/r), B′ = max(B, A·r) per day, in long double; the answer is the final A.

Validation: the sample reproduces (120.00), and 50 random rate sequences agree with an exact rational (Fraction) brute force over all hold/convert sequences, compared after rounding. Nothing was submitted to the judge; solutions are written and tested locally only.
