# J071 Zoo Planning

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J071). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A W × H city is divided into unit squares; roads run along the rows and columns that contain crosses (intersections). The zoo must be a rectangular block of unit squares containing exactly one cross. Given the crosses, find the largest possible area of the zoo.

## Answer

The prose alone does not fix how far the block may extend; the statement's figure does: the block around a cross reaches up to, but not including, the neighbouring road strips, or to the city boundary. So for a cross at (x, y), the width is (next distinct road X) − (previous distinct road X) − 1 with sentinels 0 and W + 1, the height is the analogous expression in Y, and the answer is the maximum width × height over the given crosses. In the sample the central cross gives (9 − 2 − 1) × (9 − 2 − 1) = 36.

Validation: the sample reproduces, and 60 random small cities agree with a brute force enumerating every block of squares and checking the one-cross and road-strip conditions directly. Nothing was submitted to the judge; solutions are written and tested locally only.
