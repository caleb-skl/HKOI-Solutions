# T033 Second Trip Discount Scheme

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T033). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

An undirected bus network of N ≤ 50 towns and M ≤ 1,000 routes with fares C (multiples of 5). Every second trip of the day (the 2nd, 4th, 6th, …) gets a 20% discount. Output X, the minimum fare from town 1 to town 2, and Y, the minimum fare for the round trip 1 → 2 → 1 with the trip counter continuing.

Sample: routes 1–2 (100), 1–3 (30), 1–4 (50), 2–3 (20), 2–4 (40) → X = 46, Y = 90.

## Answer

Dijkstra on the state graph (town, parity of trips taken so far): a trip departing from parity 0 costs the full fare, from parity 1 it costs 4C/5 (integral because C is a multiple of 5). X is the distance from (1, 0) to either state of town 2. For Y, the return leg's cost depends on the parity on arrival at town 2, so Y = min over p of dA[(2, p)] + dR[(2, p)], where dA is the forward distance from (1, 0) and dR comes from a Dijkstra on the reversed state graph sourced at both states of town 1.

Validation: the sample reproduces, and 120 random small networks match a Bellman–Ford computation on the same state graph. Nothing was submitted to the judge; solutions are written and tested locally only.
