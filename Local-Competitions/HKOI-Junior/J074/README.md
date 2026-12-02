# J074 Best Plan

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J074). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Plan i charges A_i + B_i·t for t minutes. For each of M customers with usage t, output the cheapest plan's fee, correct to 3 decimal places. (Two constraint sets were seen on the page during research — up to N = 6,000 / M = 50,000 with a 0.200 s limit, and up to N = M = 100,000 with a 1.000 s limit; the algorithm below covers both.)

## Answer

All inputs carry exactly 3 decimal places, so with a = 1000A, b = 1000B, s = 1000t the exact fee in millionths is the integer a·1000 + b·s. The lines b·x + a·1000 go into a Li Chao tree over s ∈ [0, 6,000,000]; each query takes the minimum and rounds half up to thousandths for printing — no floating point anywhere.

Validation: the sample reproduces (2.000, 0.700), and 60 random instances agree with exact rational (Fraction) brute force per query. Nothing was submitted to the judge; solutions are written and tested locally only.
