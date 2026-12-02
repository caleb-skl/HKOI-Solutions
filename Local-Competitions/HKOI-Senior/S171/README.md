# S171 — TV Ratings

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S171). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N channels each partition the day [0, 86400) into programmes (Σ C_i ≤ 10^5). M households start in a given on/off state on a given channel; L ≤ 10^5 chronological records (T, H, B) report button presses — B = 0 toggles power, B = j switches channel (only while on; records at the same time apply in input order, and a press takes effect at the beginning of its second). For every programme output (total household-seconds spent watching it) / (its duration), to within 10^-6 absolute or relative error, without scientific notation.

## Answer

`solution.cpp` (C++20) walks the records once per household state, emitting the watch interval [lastT, T) on the current channel whenever a press arrives (plus a final interval to 86400). Per channel it then sweeps the interval endpoints to obtain the viewer count as a step function of time and integrates it programme by programme with a monotone programme pointer — O((intervals + C_i) log) per channel.

## Verification

All 3 judge samples reproduced (Sample 2's values are 21300/6780 ≈ π and 163260/60060 ≈ e, as the page's numbers suggest). 150 random instances (multiple channels, households, same-time records, presses while off) match a direct segment-by-segment simulation.
