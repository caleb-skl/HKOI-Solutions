# S043 — Forecasting

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S043). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given N days of sales and K (2 ≤ K ≤ N), forecast each day i = K+1..N by the K-day moving average (mean of the previous K days) and output the Mean Absolute Deviation of the forecasts, rounded to 2 decimal places.

## Answer

`solution.cpp` (C++20). The absolute error on day i is |K·a_i − S_i| / K exactly, where S_i is the window sum, so the MAD is the rational Σ|K·a_i − S_i| / (K(N−K)); it is accumulated in integers (128-bit) and rounded half-up to 2 decimals, avoiding floating-point rounding surprises. (One prose line of the statement drops a "/2" in a worked estimate; the statement's own table has it right.) For K = N there are no forecast days and the MAD is undefined; the solver outputs 0.00 as a guard rather than dividing by zero — test data cannot meaningfully include that case.

## Verification

The sample (133.33) is reproduced. 200 random series match a Decimal reference computed with ROUND_HALF_UP.
