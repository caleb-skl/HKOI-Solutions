# J193 Hyper Knight II

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J193). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A knight in 3D moves in steps whose coordinate changes are a permutation of (0, ±1, ±2) (step length √5). Starting from (X, Y, Z) with |coordinates| ≤ 12000, output a route to (0, 0, 0) using at most K steps (K ≥ 12800). Any valid route is accepted.

## Answer

Two phases. Greedy phase: while the largest |coordinate| exceeds 20, if at least two coordinates are nonzero, step −2 on the largest axis and −1 on the second largest (both toward zero), which reduces the L1 norm by exactly 3; if only one axis is nonzero, use the two steps (−2, +1) and (−2, −1) on an auxiliary axis, a net −4 on the axis. Bounded phase: a BFS from the origin over the box [−28, 28]³ gives shortest routes home for every point with all |coordinates| ≤ 20. The greedy phase costs at most about (36000 − 60)/3 ≈ 12000 steps in the worst case, within the K ≥ 12800 budget.

Validation: all three samples produce valid routes (the BFS even finds a 3-step route for the third sample, where the page shows 5), and routes from 68 starting points — including all (±12000)³ extremes and single-axis cases — were checked step by step: every step is a legal move, the route ends at the origin, and the worst route length seen is 12000 steps. Nothing was submitted to the judge; solutions are written and tested locally only.
