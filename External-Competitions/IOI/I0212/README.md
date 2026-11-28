# I0212 - Utopia Divided

Source: HKOI Judge — IOI 2002 "Utopia Divided" (External Competitions / IOI). Time limit 1.000 s; memory limit 32 MB.

## Problem

You start at (0, 0) on an integer grid. You are given 2N distinct positive code numbers (1 ≤ N ≤ 10,000, each number ≤ 100,000) and a sequence of N quadrant numbers d_i (1 = (+,+), 2 = (−,+), 3 = (−,−), 4 = (+,−)). Use every code number exactly once by forming N pairs; the pair (x, y) printed on line i is itself the signed move for step i, added to the current position. After step i the position must lie strictly inside quadrant d_i (a coordinate of 0 does not count). Output the N pairs (plain integers, no "+" signs), or 0 alone if no arrangement works. Any valid arrangement is accepted.

## Samples

Input `N=4`, numbers `7 5 6 1 3 2 4 8`, quadrants `4 1 2 1`: one valid output is the pairs (7, −1), (−5, 2), (−4, 3), (8, 6), giving positions (7, −1), (2, 1), (−2, 4), (6, 10). A second sample served in another page version (numbers `2 5 4 1 7 8 6 3`, quadrants `4 2 2 1`) is also satisfiable under the same rules, e.g. by (3, −2), (−4, 5), (−6, 1), (8, 7).

Note: one served version's prose described the move differently (as if the pair were unsigned magnitudes combined with the current position), but both served samples only check out under the reading above — the printed pair is the signed move — so that is what is archived.

## Answer

See `solution.py`: a memoised depth-first search over the steps in which each step's pair is drawn from the 5 smallest remaining numbers, trying moves in order of increasing resulting |x| + |y|; if that windowed search fails it retries with a window of 9 and finally with no window, so a printed 0 is exact. Verified against an exhaustive step-by-step oracle on all 64 quadrant sequences for N = 3, on random instances for N = 4–8, on both samples, and on random instances up to N = 30 (solved instantly). It is a correct reference construction rather than the linearithmic algorithm the limits allow for: on some large random instances the search can be slow.

---
Statement summary based on the HKOI Judge task page. Copyright IOI organizer. Task used under fair use as a license was not specified.
