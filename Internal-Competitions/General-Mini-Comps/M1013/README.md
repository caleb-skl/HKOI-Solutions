# M1013 Showstopper

Source: [HKOI Online Judge — M1013](https://judge.hkoi.org/task/M1013) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

A show has N acts. Act i is the arithmetic progression X, X + Z, X + 2Z, … taken while the term is ≤ Y; each input line gives X Y Z in that order. Across all acts, exactly one value — the corrupted value — appears an odd number of times (or there is none). Print the corrupted value and the number of times it appears, or print `No corruption` if there is none. (1 ≤ N ≤ 100,000; 1 ≤ X, Y ≤ 10^9; 0 ≤ Z ≤ 10^9.)

Samples: acts (3, 6, 1), (2, 4, 2), (2, 5, 1), (6, 6, 1) → `4 3` (the value 4 appears 3 times, every other value an even number of times). Two identical acts (1, 10, 1), (1, 10, 1) → `No corruption`.

## Answer

[solution.cpp](solution.cpp). Sequences can have ~10^9 terms, so nothing is enumerated. Let F(t) be the parity (mod 2) of the total number of terms ≤ t over all acts; each act's contribution is a clamped floor division, so F costs O(N). Since only the corrupted value v has odd multiplicity, F(t) = 0 for t < v and F(t) = 1 for t ≥ v, and v is found by binary search; its exact count is then summed act by act. Two statement gaps are handled by convention and documented here: an act with X > Y is empty, and a degenerate act with Z = 0 and X ≤ Y (whose progression as printed never terminates) is treated as the single value X occurring once. Verified against direct enumeration on random small acts (0 mismatches); both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
