# M19A4 The Last Digit

Source: Internal Competitions / Brain Teasers — M19A4 The Last Digit (2019 April Fool's Contest, author percywtc). 1 s / 256 MB.

## Problem

A dialogue establishes that the last digit of 2019! is 0, then asks: given N (0 ≤ N ≤ 41), output the last digit of **N!!!** — read as the triple factorial N·(N−3)·(N−6)·… down to the smallest term ≥ 1 (the standard multifactorial meaning of "!!!", and the only reading under which the bound 41 and the three samples are all meaningful). Samples: 1 → 1, 2 → 2, 10 → 0 (10·7·4·1 = 280).

## Answer

Only the product mod 10 matters, so the filed program multiplies the terms mod 10 — exact for every N. The resulting last digits for N = 0…41 (0!!! is the empty product, 1) are:

for N = 0…12: 1, 1, 2, 3, 4, 0, 8, 8, 0, 2, 0, 0, 4 — and 0 for every N from 13 to 41. The occasional nonzero values at small N (6!!! = 18 → 8, 9!!! = 162 → 2, 12!!! = 1944 → 4) are exactly what the triple-factorial reading predicts.

File: `solution.cpp` (C++17).
