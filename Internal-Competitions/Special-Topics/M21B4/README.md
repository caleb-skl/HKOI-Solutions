# M21B4 OCaml List Exclusion

Source: Internal Competitions / Special Topics — M21B4 OCaml List Exclusion. Function task, OCaml only, 1.000 s / 256 MB.

## Problem

Write `exclude : 'a list -> int list -> 'a list`: `exclude l exc` returns `l` with the elements whose 1-based indices appear in `exc` removed. Lengths of `l` and `exc` are at most 10⁵; `exc` is distinct and sorted ascending, with values in [1, 10⁵] that may exceed the length of `l`. The page's template driver reads two lines of space-separated integers and prints the result the same way (the function itself is polymorphic; the driver instantiates it at `int`). Samples: exclude [2;3;5;7;11;13;17;19] [4;7] = [2;3;5;11;13;19]; exclude [3;1;4;1;5] [4;5;100] = [3;1;4]. (The driver as printed on the page shows the same duplicated `then []` rendering as M21B3's; the filed copy uses the compilable single-`then` form.)

## Answer

One simultaneous walk: carry the 1-based index and both list heads; when the index equals the next excluded value, drop the element and advance both; otherwise keep it. O(|l| + |exc|). Verified locally with OCaml 4.14 against both samples and the empty-list cases.

File: `solution.ml` (OCaml, in the judge's template format).
