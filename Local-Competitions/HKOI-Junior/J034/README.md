# J034 Bridge

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J034). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Two points lie on one bank of a river and two on the other (the first two input points, then the last two). A bridge is a straight segment joining one point on each bank. Find the shortest possible bridge length, correct to 3 decimal places.

## Answer

Take the minimum Euclidean distance over the four cross-bank pairs and print it rounded to 3 decimals. (Square roots of integers are integers or irrationals, so no rounding boundary case can arise.)

Validation: the sample reproduces (√2 ≈ 1.414), and 40 random point sets agree with exact distance computations. Nothing was submitted to the judge; solutions are written and tested locally only.
