# M21A7 Rainbow Scrabble

Source: Internal Competitions / Brain Teasers — M21A7 Rainbow Scrabble (2021 New Year Contest, author kctung). 1.000 s / 256 MB.

## Problem — as printed, and as deduced

Input: T, then T strings of uppercase letters and "_" (length ≤ 7); output one integer per string. No scoring rule is printed. Standard Scrabble values fit the first sample but fail the second (AHAHAHA would be 16, not 0), so the values are something else. Solving the two samples as one system gives a consistent assignment in which the only nonzero letters are R = 1, O = 2, Y = 3, G = 4, B = 5, I = 6, V = 7 — the initials of the rainbow's colours in order: **R**ed, **O**range, **Y**ellow, **G**reen, **B**lue, **I**ndigo, **V**iolet. Every other character, including the blank "_", scores 0.

That rule reproduces all 16 sample cases exactly: E_GLISH → G + I = 10, HKOIORG → 2 + 6 + 2 + 1 + 4 = 15, XVI → V + I = 13, RRRRRRR → 7, AHAHAHA → 0, WHAAAAT → 0, WAIT → I = 6, WHY → Y = 3, G_G → 8.

File: `solution.cpp` (C++17).
