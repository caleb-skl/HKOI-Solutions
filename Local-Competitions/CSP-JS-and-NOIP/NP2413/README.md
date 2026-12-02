# NP2413 — 染色 (color)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2413). Time limit 1.000 s, memory 512 MB. File I/O: read from color.in, write to color.out. (The problem statement is © China Computer Federation.)

## Problem

Colour each element of an array A (n ≤ 2×10⁵, A_i ≤ 10⁶, T ≤ 10 cases) red or blue. For each position i, if the nearest element to its left with the same colour has value A_i, position i scores A_i; otherwise it scores 0. Maximise the total score.

Samples: [1, 2, 1] → 1; [1, 2, 3, 4] → 0; [3, 5, 2, 5, 1, 2, 1, 4] → 8. (The page's printed C vector for the third case transposes the entries at positions 6 and 7 — they should be 2 and 1 — but the total 8 is correct.)

## Answer

`solution.cpp` (C++17). DP over positions with state w = the value of the most recent element of the colour not used by position i (w = 0 if that colour is still unused). The pair (A_i, w) is a sufficient statistic: position i+1 scores A_{i+1} exactly when the most recent element of its chosen colour has that value — A_i if it takes position i's colour, w if it takes the other colour. Transitions, with u = A_i and v = A_{i+1}:

- same colour as i: every state gains v if u = v, else 0 — applied as a lazy uniform offset;
- other colour: the new state is keyed u, with value max over w of (dp(w) + [w = v]·v) = max(global best, dp(v) + v), computed from the pre-bonus values.

The answer is the best state value after the last position. O(n + max A) per case; the map is an array indexed by value with only touched keys reset between cases.

## Verification

All three samples reproduce (1, 0, 8). 200 random arrays (n ≤ 11, values ≤ 4) against exhaustive enumeration of all 2ⁿ colourings: 0 mismatches.
