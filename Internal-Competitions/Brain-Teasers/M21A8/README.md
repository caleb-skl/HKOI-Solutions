# M21A8 -?+|?

Source: Internal Competitions / Brain Teasers — M21A8 -?+|? (2021 New Year Contest, author kctung). 1.000 s / 256 MB.

## Problem — as printed, and as deduced

Input: T, then T lines each containing two pairs of integers (a b c d), all in [0, 9]. Output per case: 0, 1 or 2. No rule is printed and the title's symbols are unexplained. The deduced rule that fits all five sample cases is simply **how many of the two positions agree between the pairs**: output = [a = c] + [b = d]. Check: (2 0 | 2 1) → 1; (2 0 | 2 0) → 2; (2 0 | 1 9) → 0; (2 0 | 0 2) → 0; (1 1 | 8 8) → 0.

The sample is small, so the rule is filed as the simplest consistent explanation rather than a certainty.

File: `solution.cpp` (C++17).
