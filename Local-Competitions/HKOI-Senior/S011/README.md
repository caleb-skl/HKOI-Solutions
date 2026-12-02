# S011 — Activities

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S011). Time limit 2.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

n activities (1 ≤ n ≤ 750) with start/end times as YYYYMMDDHH integers (years 1999/2000). Two activities do not overlap if one ends not later than the other begins (touching is allowed). Find the maximum number of activities that can be attended and list them.

## Answer

`solution.cpp` (C++20). Greedy by earliest end time: take an activity whenever its start is at least the end of the last taken one — optimal for interval scheduling with this non-overlap rule. The count is printed first, then the chosen 1-based activity numbers, one per line, in attendance order (the statement does not pin the listing order; the sample's list is both chronological and increasing).

## Verification

The sample (3; activities 1, 3, 5 — note 3 ends at 14 and 5 starts at 14, exercising the touching rule) is reproduced. 150 random instances: every emitted set is feasible and has brute-force-optimal size.
