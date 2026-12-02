# M17A6 Morse's Circle

Source: Internal Competitions / Brain Teasers — M17A6 Morse's Circle (2017 April Fool's Contest, author cmli). 1 s / 256 MB.

## Problem — as printed, and as deduced

The whole statement is: "The author of this task is so careless that he has typed the problem's name wrong!" Input: one integer N (1 ≤ N ≤ 31). Output: one integer. The mistyped name is **Moser's circle problem**: the maximum number of regions a circle is divided into by all chords between N points on its circumference. The samples are that sequence: 1 → 1, 2 → 2, 3 → 4, 10 → 256.

## Answer

Regions = C(N, 4) + C(N, 2) + 1 (for N = 31: 31,931). Verified on all four samples.

File: `solution.cpp` (C++17).
