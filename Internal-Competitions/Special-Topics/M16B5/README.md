# M16B5 AVX Pascal's Triangle

Source: Internal Competitions / Special Topics — M16B5 AVX Pascal's Triangle (2016 Misc CS Topics). C only (function task), 4.000 s / 256 MB.

## Problem

Optimise the given function `void ncr(int n, int* result)`, which fills result[i] = C(n, i) mod 1,000,000,007 for the n-th row of Pascal's triangle. The given code is the O(n²) row-by-row recurrence with a full-array memcpy per row; the test table runs to N = 100,000 (given code 10.614 s for the grouped Tests 6–10; author's best 1.594 s). Samples: n = 6 → 1 6 15 20 15 6 1; n = 10 → 1 10 45 120 210 252 210 120 45 10 1.

## Answer

`solution.c` keeps the page's frame (including its global scratch array) and computes the row in O(n): factorials up to n, one modular inverse of n! via Fermat's little theorem (the modulus is prime and n < modulus), inverse factorials descending, then result[i] = n! · invfact[i] · invfact[n−i] mod p. The values are identical to the recurrence's. Verified locally: both samples plus complete rows for n = 0, 1, 2, 3, 17, 100, 999, 5000 against exact binomials — all correct, in milliseconds where the given code needs seconds.

File: `solution.c` (C).
