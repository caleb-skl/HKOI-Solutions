# I1512 — Scales

Source: https://judge.hkoi.org/task/I1512 · Time limit: 1.000 s · Memory limit: 256 MB · Languages on the judge: C++, C++11, C++14, C++17, C++20, C, Pascal only

## Problem

There are N coins, labelled 1 … N, each with a different weight. Sort the coins by weight using a special balance scale. The scale has three pans; you place at most one coin on each pan, and the scale tells you which of the three coins is the heaviest. Your program is run several times (runs); in each run the grader calls your function `order` once, and you must fill the array W with the coin numbers in increasing order of weight. Three grader functions are available:

- `int getHeaviest(int A, int B, int C)` — the heaviest of the three (distinct) coins.
- `int getMedian(int A, int B, int C)` — the median of the three (distinct) coins.
- `int getNextLightest(int A, int B, int C, int D)` — the lightest coin among A, B, C that is heavier than D; if none of A, B, C is heavier than D, the lightest among A, B, C. (A, B, C, D all distinct.)

Let x be the number of calls to getHeaviest and getMedian, y the number of calls to getNextLightest, and r the number of runs. If the total number of calls x + y in a run is at most Q (the largest N over all runs), the run scores 100 points; otherwise it scores 100 / [r((x + y)/5 + 1)] (as rendered on the page).

## Implementation

Implement `int order(int N, int X[], int W[])`, where X is the initial order of the coins (X[i] is the i-th coin in the initial order). Fill W[0..N−1] with the coins in increasing order of weight. Include "scales.h".

## Samples

A sample run is tabulated on the page (the coins in increasing order of weight are 3, 4, 6, 2, 1, 5), showing calls such as getMedian(4, 5, 6) → 6, getHeaviest(3, 1, 2) → 1, getNextLightest(2, 3, 4, 5) → 3, getNextLightest(1, 6, 3, 4) → 6, getHeaviest(3, 5, 6) → 5.

## Constraints

Subtasks: (1) 13 pts, N ≤ 9; (2) 17 pts, N ≤ 60; (3) 23 pts, N ≤ 200; (4) 22 pts, N ≤ 400; (5) 25 pts, N ≤ 1000.

## Notes

Two rows of the page's sample run are wrong: the row for getMedian(1, 5, 6) gives the correct return 1 but its explanation calls coin 1 "the heaviest" (it is the median; the order is 6 < 1 < 5), and the row for getMedian(2, 4, 6) gives the return value 1, which is impossible — 1 is not among the arguments; the correct median is 6 (order 4 < 6 < 2). The archived program is correct rather than call-optimal: it compares two coins A, B by querying getHeaviest and getMedian on (A, B, C) for any third coin C (the two answers identify the heaviest and the median of the three, hence the order of A and B), and sorts with merge sort — about 2·N log N calls, far above the Q-call threshold for full marks. With fewer than 3 coins no grader query is legal at all (every query needs 3 or 4 distinct coins), so for N ≤ 2 the program can only return the coins as given. The page's footer: "Copyright © IOI 2015 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified."

## Answer

See [`solution.py`](./solution.py) in this folder. It defines `order(N, X, getHeaviest, getMedian, getNextLightest)` with the grader functions passed in as callables and returns the sorted list W.

---
Copyright IOI 2015 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence (as stated on the judge).
