# M21B2 OCaml Fractal String

Source: Internal Competitions / Special Topics — M21B2 OCaml Fractal String. Function task, OCaml only, 1.000 s / 256 MB.

## Problem

The fractal strings are defined by s(1) = "a", and for n > 1, s(n) = s(n−1) c s(n−1), where c is the smallest lowercase letter not occurring in s(n−1). Write the recursive function `generate : int -> string` returning s(n), for 1 ≤ n ≤ 22. The page's template supplies the driver: read one integer, print the returned string. Sample: 3 → "abacaba". (Hence |s(n)| = 2^n − 1; |s(22)| = 4,194,303.)

## Answer

Since s(n−1) uses exactly the letters 'a'…('a' + n − 2), the middle letter for s(n) is always 'a' + n − 1, so `generate` builds the string with a recursive helper over a `Buffer`: build(1) writes 'a'; build(k) writes build(k−1), the letter 'a' + k − 1, then build(k−1) again. This is O(2^n) total work — a naive `^`-concatenation recursion costs O(n · 2^n) in copying and risks the time limit at n = 22. Verified locally with OCaml 4.14: the sample, s(1) = "a", s(4) = "abacabadabacaba", and exact lengths 2^n − 1 for n = 5, 10, 22.

File: `solution.ml` (OCaml, in the judge's template format).
