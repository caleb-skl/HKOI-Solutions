# M21B3 OCaml List Toggle

Source: Internal Competitions / Special Topics — M21B3 OCaml List Toggle. Function task, OCaml only, 1.000 s / 256 MB.

## Problem

Write `toggle : int list -> int list` returning the list with every second element's sign toggled — the 2nd, 4th, 6th, … elements (1-indexed) are negated, the others unchanged, as the samples fix: [1;2;3;4] → [1;−2;3;−4] and [2;3;−5;−7;9] → [2;−3;−5;7;9]. Length 0 to 10⁵; elements in [−10¹⁸, 10¹⁸]. The page's template supplies the driver: read one line of space-separated integers, apply `toggle`, print space-separated. (The driver as printed on the page shows a duplicated `then []` line in `read_ints`; the filed copy uses the compilable single-`then` form, with the parsing logic otherwise unchanged.)

## Answer

A single index-tracking recursion: walk the list with a position counter starting at 0, negating elements at odd positions. OCaml's 63-bit `int` comfortably holds ±10¹⁸ and their negations. Verified locally with OCaml 4.14 against both samples, the empty list, and the extreme values ±10¹⁸.

File: `solution.ml` (OCaml, in the judge's template format).
