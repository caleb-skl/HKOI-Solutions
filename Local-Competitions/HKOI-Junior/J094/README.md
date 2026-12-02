# J094 Full

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J094). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A minibus of capacity M starts with K passengers from stop 1; Q_i of them alight at intermediate stop i, W_i people wait there, and anyone boarding at an intermediate stop rides to the final stop. Boarding at stop i pays N − i dollars. Company rule: at every intermediate stop where someone waits, at least one person must be able to board. Choose the boardings at each stop to maximise income, and output the income and the boarding plan.

## Answer

Let x_i be the boardings at stop i. Capacity is a set of prefix constraints Σ_{t≤j} x_t ≤ M − K + Σ_{t≤j} Q_t (occupancy can only grow after each stop's alighting), and the rule forces x_i ≥ 1 when W_i > 0. Since fares decrease along the route, the optimum is greedy: assign the mandatory boardings, then hand out extras from the earliest stop onward, each stop's extra limited by the minimum remaining prefix slack over all later constraints (suffix minima of cap − mandatory prefix).

Validation: the sample reproduces (income 28, boardings 4 3 1 1), and 120 random small routes agree with an exhaustive search over all feasible boarding vectors, with the printed plan also checked for feasibility and income. Nothing was submitted to the judge; solutions are written and tested locally only.
