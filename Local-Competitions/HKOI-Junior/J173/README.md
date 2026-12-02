# J173 Fibonacci Word

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J173). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

The Fibonacci word is the limit of F_1 = "0", F_2 = "01", F_n = F_{n−1}F_{n−2}. Answer up to 10⁵ queries: given L, R ≤ 10¹⁸ and a binary pattern W with |W| ≤ 10, count the occurrences of W in F[L..R] (Σ|W| ≤ 10⁵).

## Answer

Lengths |F_n| grow like Fibonacci numbers and exceed 10¹⁸ by n ≈ 90. For each distinct pattern, precompute cntFull[n], the number of occurrences in all of F_n, bottom-up: cntFull[n] = cntFull[n−1] + cntFull[n−2] plus the occurrences straddling the junction, which are checked against a window built from the stored first and last |W| − 1 characters of each F_n. A prefix count — occurrences ending by position X — recurses down the decomposition: fully inside the left block it uses cntFull, in the right block it recurses, and junction straddles are checked against the same windows. The answer for [L, R] is prefEnd(R) − prefEnd(L − 1), minus the at most |W| − 1 occurrences that start before L but end inside the range, which are tested directly with a character-access recursion on F.

Validation: all four samples reproduce, and 400 random queries against a materialised prefix of F (length 317,811) all agree. Two bugs were caught during validation: an off-by-one in the junction window start, and a missing lower-bound clamp for short blocks. Nothing was submitted to the judge; solutions are written and tested locally only.
