# M21A1 Connected Components

Source: Internal Competitions / Brain Teasers — M21A1 Connected Components. 1.000 s / 256 MB.

## Problem — as printed, and as deduced

The page gives no description at all, only: input is T then T words (one per line); output one integer per word. The rule must be deduced from the sample (12 words). The title is the hint: drawing the word divides the plane into regions — **connected components of the background** — and the number of regions is 1 (the outer region) plus the number of enclosed areas (counters) inside the letters:

    answer = 1 + Σ holes(letter)

with the standard letter counters: A, D, O, P, Q, R = 1; B = 2; a, b, d, e, g, o, p, q = 1 (the eye of "e" is enclosed in normal text fonts, and double-storey "a"/"g" have one counter each); digits 0, 6, 9 = 1 and 8 = 2. This reproduces the whole sample exactly:

tree 3 (e×2 + 1), TREE 2 (R + 1), forest 3 (o, e + 1), connected 5 (o, e×2, d + 1), disconnected 6 (d×2, o, e×2 + 1), ALICE 2 (A + 1), BOB 6 (B×2, O + 1), QWERTY 3 (Q, R + 1), hkoi 2, HKOI 2, HappyNewYear 7 (a×2, p×2, e×2 + 1), WINGS 1 (no counters — just the outer region).

Verified by running the filed program on the sample: all 12 outputs match.

File: `solution.cpp` (C++17).
