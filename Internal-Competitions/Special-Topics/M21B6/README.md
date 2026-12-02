# M21B6 OCaml Next Permutation

Source: Internal Competitions / Special Topics — M21B6 OCaml Next Permutation. Function task, OCaml only, 1.000 s / 256 MB.

## Problem

Write `next_permutation : int list -> int list option` returning `Some r`, where r is the smallest permutation of the input list that is lexicographically larger than it (the page's wording is "the smallest permutation of itself that is larger than itself", with lexicographic comparison stated in the note), or `None` if there is none. The list has 1 to 10⁵ distinct elements, each in [1, 10¹⁸]. The page's template driver reads one line of space-separated integers and prints the result space-separated, or the word `None`. Samples: [5;4;3;2;1] → None; [6;1;8;7;9] → Some [6;1;8;9;7].

## Answer

The standard algorithm, run on an array copy: scan from the right for the first position i with a[i] < a[i+1] (none → None); swap a[i] with the smallest larger element in the suffix (found by scanning from the end, since the suffix is decreasing); reverse the suffix. O(N). Verified locally with OCaml 4.14 against both samples, the single-element case, and 200 randomised brute-force comparisons over all permutations of small lists.

File: `solution.ml` (OCaml, in the judge's template format).
