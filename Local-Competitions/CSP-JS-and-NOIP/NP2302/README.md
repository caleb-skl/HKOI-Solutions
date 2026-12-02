# NP2302 — 公路 (road)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2302). Time limit 1.000 s, memory 512 MB. File I/O: read from road.in, write to road.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

n ≤ 10⁵ stations in a line; station i to i+1 is v_i km apart. Station i sells fuel at a_i yuan per litre, in whole litres only. The tank is unlimited, one litre drives d km, and the car starts at station 1 with an empty tank. Find the minimum total fuel cost to reach station n.

Sample: n = 5, d = 4, v = 10 10 10 10, a = 9 8 9 6 5 → 79 (buy 3 litres at station 1, 5 at station 2, 2 at station 4).

## Answer

`solution.cpp` (C++17). Greedy with next-cheaper lookahead: any fuel bought at a station priced ≥ a_i before the next cheaper station can be shifted to station i without hurting feasibility (the tank is unlimited), so at station i buy exactly enough whole litres to reach the next station with a_j < a_i (or station n), rounding up: buy = max(0, ⌈(need − range)/d⌉), where range is the remaining range on arrival. Next-cheaper indices come from a monotone stack; all arithmetic in 64-bit. O(n).

## Verification

Sample reproduces (79). 200 random small instances against a DP over (station, remaining range) that considers every possible purchase amount: 0 mismatches.
