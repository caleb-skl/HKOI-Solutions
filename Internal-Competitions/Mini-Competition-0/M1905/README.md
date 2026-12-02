# M1905 Zero and His Dice

Source: [HKOI Online Judge — M1905](https://judge.hkoi.org/task/M1905) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Throw N fair dice (faces 1–6, implied by the explanation table) and count the sum S dot by dot on five fingers cyclically; for each finger, output the probability that the last dot lands on it, as a modular fraction mod 1,000,000,007. N can have up to ~10⁶ digits.

Sample: N = 1 → 333333336, then 166666668 four times (i.e. 1/3 for finger 1, 1/6 for the rest).

## Answer

[solution.cpp](solution.cpp). Counting sums by residue mod 5, the one-die transition is circulant with eigenvalues 6 (for the trivial root) and ω^k for the other 5th roots of unity ω — so the count for residue r is (6^N + 4)/5 when r ≡ N (mod 5) and (6^N − 1)/5 otherwise. With 6^N mod p and N mod 5 computed digit by digit from the input string, each probability follows. Verified by enumeration for N ≤ 6 and against big-integer evaluation for huge N.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
