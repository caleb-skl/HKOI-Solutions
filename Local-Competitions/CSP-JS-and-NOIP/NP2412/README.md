# NP2412 — 超速檢測 (detect)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2412). Time limit 2.000 s, memory 512 MB. File I/O: read from detect.in, write to detect.out. (The problem statement is © China Computer Federation.)

## Problem

A road of length L has speed limit V and m detectors at increasing positions p_1 < … < p_m. Car i enters at position d_i with speed v_i > 0 and constant acceleration a_i, leaving at L or when its speed reaches 0. A car is judged speeding if at some switched-on detector it passes (entry and exit positions included) its instantaneous speed exceeds V. Output two numbers per dataset: (1) how many cars are speeding when all detectors are on; (2) the maximum number of detectors that can be switched off while every speeding car is still caught by at least one on detector. T ≤ 20 datasets, n, m ≤ 10⁵.

Sample: L = 15, V = 3, cars (0,3,0), (12,4,0), (1,1,4), (5,5,−2), (6,4,−4), detectors at 2, 5, 8, 9, 15 → 3 3.

## Answer

`solution.cpp` (C++17). The speed at position p satisfies speed² = v_i² + 2 a_i (p − d_i), so the car speeds at p iff 2 a_i (p − d_i) > V² − v_i² — a single integer inequality valid for every sign of a_i (no floating point anywhere). The car passes exactly the detectors in [d_i, L]; the predicate is monotone in p (increasing for a_i > 0, decreasing for a_i < 0, constant for a_i = 0), so each car's speeding detectors form one contiguous index interval [l_i, r_i], located by binary search. Part 1 counts the cars with a nonempty interval. Part 2 is the minimum number of points hitting all intervals (greedy by right endpoint); the answer is m minus that count.

## Verification

Sample reproduces (3 3). 300 random small instances against an exact brute force (per-detector speed² checks with integers, then subset search for the minimum hitting set): 0 mismatches.
