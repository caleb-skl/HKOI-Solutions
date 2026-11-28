# I1521 — Horses

Source: https://judge.hkoi.org/task/I1521 · Time limit: 1.500 s · Memory limit: 256 MB · Languages on the judge: C++, C++11, C++14, C++17, C++20, C, Pascal only

## Problem

Mansur starts with a single horse. There are N years, numbered 0 … N−1. In year i the herd grows by the coefficient X[i]: a herd of h horses at the start of year i becomes h · X[i] horses at its end. Horses can only be sold at the end of a year: at the end of year i, any number of horses may be sold, each for Y[i]. Mansur wants the largest amount of money he could have obtained by choosing the selling moments optimally. Then his memory improves: there are M updates, each changing one X[i] or one Y[i] (cumulatively), and after each update the same maximum must be reported again. All answers are required modulo 1,000,000,007.

## Implementation

Implement three functions (include "horses.h"): `int init(int N, int X[], int Y[])` — called once, returns the maximum for the initial values; `int updateX(int pos, int val)` — sets X[pos] = val and returns the new maximum; `int updateY(int pos, int val)` — sets Y[pos] = val and returns the new maximum. All values of X[i] and Y[i], initial and updated, are between 1 and 1,000,000,007 inclusive.

## Examples

With N = 3, X = [2, 1, 3], Y = [3, 4, 1]: the herd is 2 horses after year 0 and still 2 after year 1; selling both at the end of year 1 gives 2 · 4 = 8, so init returns 8. After updateY(1, 2): sell one horse after year 0 (3), the remaining horse becomes 3 horses after year 2 and is sold for 3 · 1 = 3; the total is 6, so updateY returns 6.

## Constraints

1 ≤ N ≤ 500,000; 1 ≤ X[i], Y[i] ≤ 1,000,000,000 (the function contract above states the value bound as 1,000,000,007). Subtasks: (1) 17 pts, N ≤ 20 and all X[i] = Y[i] = 1; (2) 25 pts, N ≤ 1,000; (3) 31 pts, N ≤ 500,000 with all values ≥ 2; (4) 27 pts, N ≤ 500,000, no further restriction.

## Notes

The maximum equals max over j of (X[0] · X[1] · … · X[j]) · Y[j]: a horse held to the end of year j is worth Y[j] times the growth it underwent, every horse faces the same choice, and splitting the herd between two selling times never beats the best single time (the example's split after the update only ties). The archived program keeps a segment tree whose nodes store, for their segment, the product of X and the best such value relative to the segment start; neighbours combine as prod = A.prod · B.prod and best = max(A.best, A.prod · B.best). Because the true products are astronomically large, the max is selected by comparing logarithms while the reported value is tracked exactly modulo 1,000,000,007 — the standard approach for this task. It reproduces the example (8, then 6) and was verified against exact brute force on random init/update sequences. The page's footer: "Copyright © IOI 2015 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified."

## Answer

See [`solution.py`](./solution.py) in this folder. It defines `init(N, X, Y)`, `updateX(pos, val)` and `updateY(pos, val)` over module-level state.

---
Copyright IOI 2015 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence (as stated on the judge).
