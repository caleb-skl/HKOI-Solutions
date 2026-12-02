# S262 Even the Rhythm

Source: HKOI judge, Local Competitions — HKOI Senior (judge.hkoi.org/task/S262). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Each of N bars has duration A_i. Choose a spacing X_i that divides A_i, so bar i contains A_i / X_i notes, with the total number of notes at most K. Minimise the instability max X_i − min X_i, and output any achieving choice.

## Answer

For a window [L, R] of spacings, the best choice for each bar is its largest divisor inside the window (fewest notes); the window is feasible iff every bar has a divisor in it and the resulting note total is at most K. Feasibility is monotone in R for fixed L, and the minimal feasible R is non-decreasing in L, so a two-pointer sweep over the distinct divisor values finds the narrowest feasible window: bars are grouped by equal A_i, each group's pointer to its largest divisor ≤ R advances monotonically through its divisor list (driven by divisor buckets), and lazy buckets drop groups whose current divisor falls below L. The assignment is reconstructed from the best window.

Validation: all four samples reproduce (including the printed assignments), and 200 random small instances agree with exhaustive enumeration of all divisor choices. Nothing was submitted to the judge; solutions are written and tested locally only.
