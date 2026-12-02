# G273 — Light Rail Rides

Source: HKGOI, Local Competitions (https://judge.hkoi.org/task/G273). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N rides (N ≤ 10⁵); ride i costs C_i and immediately refunds R_i afterwards. Before paying for each ride the balance must be strictly greater than $0; after paying (before the rebate) it may not drop below −$50. Find the minimum integer initial balance that completes all rides.

## Answer

`solution.cpp` (C++20). Track the balance offset o relative to the initial balance B (o starts at 0, o += R_i − C_i per ride). Ride i forces B ≥ 1 − o (strict positivity, integer balance) and B ≥ C_i − 50 − o; the answer is the maximum of these bounds. Sample 2 pins the strictness: an initial 50 leaves exactly $0 before ride 2 and is not enough — the answer is 51.

## Verification

Both samples reproduced. 200 random ride lists match a brute-force search over initial balances.
