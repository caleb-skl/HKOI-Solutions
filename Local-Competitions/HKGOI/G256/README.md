# G256 — Smart Reservoir

Source: HKGOI, Local Competitions (https://judge.hkoi.org/task/G256). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

The water level d is measured relative to a gate. N events (N ≤ 100000): a value a ≠ 0 is a change event, d := d + a; a value 0 is a gate-open event, d := 0 if d > 0, else unchanged. For each of Q initial levels X_i (Q ≤ 100000), output the final level after all events.

## Answer

`solution.cpp` (C++20). The event functions are closed in the family f(X) = min(X + s, c): a change event sends (s, c) to (s + a, c + a), and a gate event sends c to min(c, 0). One O(N) pass computes (s, c); each scenario is then answered in O(1).

## Verification

Both samples reproduced (−11, −1; and 6). 200 random instances match direct per-scenario simulation.
