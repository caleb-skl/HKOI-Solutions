# M21B1 OCaml 3n+1 Problem

Source: Internal Competitions / Special Topics — M21B1 OCaml 3n+1 Problem. Function task, OCaml only, 1.000 s / 256 MB.

## Problem

For a starting positive integer n, repeatedly replace n by n/2 (n even) or 3n + 1 (n odd) until reaching 1 (the 3n + 1 conjecture). Write the recursive function `count : int -> int` returning the number of elements in the sequence starting with n, including n itself and the final 1. It is guaranteed that 1 ≤ n ≤ 10⁵. The page's template supplies the driver: read one integer, apply `count`, print the result. Samples: 13 → 10, 6 → 9, 1 → 1.

## Answer

Direct recursion following the definition: `count 1 = 1`, otherwise 1 + count of the successor. For n ≤ 10⁵ the sequence peaks below 10¹⁰ and runs at most a few hundred steps, so plain recursion is far inside the limits. Verified locally with OCaml 4.14 against all three samples and a Python Collatz reference on edge cases (27, 871, 6171, 77031, 99999, 100000) plus random values — all match.

File: `solution.ml` (OCaml, in the judge's template format).
