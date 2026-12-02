# M21A4 TONEMONO

Source: Internal Competitions / Brain Teasers — M21A4 TONEMONO. 1.000 s / 256 MB.

## Problem — as printed

No description at all. Input: T (1 ≤ T ≤ 10⁴), then per case n (1 ≤ n ≤ 10⁴, sum of n ≤ 10⁴) and n integers a_i (−10⁹ ≤ a_i ≤ 10⁹). Output per case: a single integer — and in the sample that integer is always −1, 0 or 1. The title is an anagram of MONOTONE, but no property of the array is ever stated.

Sample (T = 7), transcribed exactly:
[0] → −1 · [0, 1] → 1 · [4, 2, 7, 5] → 1 · [1, 4, 2, 8, 5, 7] → 0 · [7, 7, 7, −10, −10, −10] → 1 · [−4, −3, −2, −1, 1, 2, 3, 4] → 0 · [3, 1, 4, 1, 5, 9, 2, 6, 5] → −1

## Why this is filed documentation-only

The obvious reading of the title — classify the array's monotonicity — is refuted by the sample itself: [0, 1] and [−4, −3, −2, −1, 1, 2, 3, 4] are both strictly increasing yet map to 1 and 0, and the weakly decreasing [7, 7, 7, −10, −10, −10] also maps to 1. A systematic search over candidate rules (signs of sums, alternating sums, first/last-half comparisons, inversion parity and counts, circular-difference signatures, rotation-of-monotone tests, record counts, sorting-permutation sign, mean/median comparisons) found none consistent with all seven cases. With the rule nowhere stated and the sample insufficient to pin it down, this task is documented rather than solved, in line with the archive's treatment of other underdetermined tasks.
