# M19A8 An Easy Question

Source: Internal Competitions / Brain Teasers — M19A8 An Easy Question (2019 April Fool's Contest, author percywtc). 1 s / 256 MB.

## Problem

Given a simple linear equation with one unknown x, find x. The input is a single string of length ≤ 10 consisting of digits, '+', '-', '=' and 'x', with exactly one 'x' and one '='; juxtaposition means multiplication ("2x"). The value of x is guaranteed to be a positive integer. Samples: 9+x=12 → 3; 15=2x+5 → 5.

## Answer

Parse each side into a·x + b (terms are constants, x, or kx, combined with + and −), then x = (b_R − b_L) / (a_L − a_R). Verified on both samples plus hand-checked cases covering x on the right, negative coefficients, and x alone (x=7, 3x=9, x+1=2x−3, 10−x=4, −x+5=2).

File: `solution.cpp` (C++17).
