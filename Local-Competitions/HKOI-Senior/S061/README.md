# S061 — Three Little Pigs

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S061). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Each of three pigs picks one design from his own list of M amounts (M ≤ 3000, amounts ≤ 10⁸). Maximise the total spend without exceeding N (≤ 3×10⁸), and output the three chosen amounts (any optimal triple).

## Answer

`solution.cpp` (C++20). Sort the second and third lists. For each amount a in the first list, sweep the second list ascending while a pointer on the third list descends — the best feasible pair for the remaining budget is found in O(M), so O(M²) overall, easily fast enough.

## Verification

The sample gives "8 5 1" (total 14 = N). 200 random instances: the emitted triple is always drawn from the lists, within budget, and attains the brute-force optimum.
