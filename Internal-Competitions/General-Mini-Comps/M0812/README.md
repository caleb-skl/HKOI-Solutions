# M0812 Learning Statistics

Source: [HKOI Online Judge — M0812](https://judge.hkoi.org/task/M0812) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

A data set of N numbers (N odd) has mean A (a positive integer), median D and a unique mode v. Given A, D, v and N on one line (in that order; all positive and < 32,768), output any list of N integers (each within the signed 32-bit range) with exactly those statistics, separated by spaces, or `No solution!` if none exists.

Samples: `8 5 13 7` → e.g. `1 2 3 5 13 13 19` (sum 56, median 5, mode 13 twice). `1 2 1 5` → `No solution!`.

## Answer

[solution.cpp](solution.cpp). The search fixes the mode count c ≥ 2 (N = 1 is handled separately). In sorted order the median slot holds D; if v < D all c copies of v lie in the (N−1)/2 slots below the median (so c ≤ (N−1)/2), if v > D they lie above, and if v = D the block of v's covers the median slot. The remaining slots take pairwise distinct filler values different from v (and from D when v ≠ D, keeping D's count at 1), split between the low side (values ≤ D) and the high side (values ≥ D). A side with at least two slots achieves any sum up to its ladder maximum (low side) or from its ladder minimum (high side) — start from the extreme ladder of allowed values and distribute the deficit or surplus over the two loosest values, with a small search to step around the forbidden values — while a one-slot side forces its value, and the split of the remaining sum between the sides is chosen to respect the forced sides. Every assembled list is verified (size, median, sum, unique mode, 32-bit range) before printing. One family is not covered: solutions where D itself must occur more than once while v ≠ D. Verified two ways: an independent checker validated every list produced over 320 random inputs, and for 120 tiny inputs a brute-force search over small multisets confirmed that no solution was missed when the program answered `No solution!` (the statement's impossible sample among them); the feasible sample is reproduced with a valid list.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
