# J124 Penicillin

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J124). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On a P × Q plate, each of N staphylococcus colonies grows for t hours into the square [x − t, x + t] × [y − t, y + t], clipped by the plate boundaries. Penicillin dropped at (h, k) diffuses s times as fast, covering [h − st, h + st] × [k − st, k + st]. Find the total colony area not covered by penicillin — with overlapping colony areas counted repeatedly, as the statement insists (and sample 3 confirms: it yields 7, not the 6 a union would give).

## Answer

Score each colony independently: its clipped square's area minus the area of its intersection with the penicillin square (the penicillin square itself needs no clipping, since colonies already lie inside the plate). Sum in 64-bit integers.

Validation: all three samples reproduce, and 150 random configurations agree with an independent rectangle computation. Nothing was submitted to the judge; solutions are written and tested locally only.
