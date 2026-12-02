# T011 Game of Life

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T011). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Standard Conway Life (B3/S23) on an infinite board. Given k ≤ 100 occupied squares at time 1 (coordinates within 1..10) and n ≤ 20, output the number of occupied squares at time n and their coordinates, sorted by x then y.

Sample: the horizontal blinker (3, 2), (3, 3), (3, 4) at n = 4 → the vertical bar (2, 3), (3, 3), (4, 3).

## Answer

Sparse simulation: keep the live set in an ordered set, count neighbours in a map each step, and apply the birth/survival rules for n − 1 steps.

Validation: the sample reproduces, and 60 random small configurations match a direct reference simulation. Nothing was submitted to the judge; solutions are written and tested locally only.
