# M1033 Simple Game

Source: [HKOI Online Judge — M1033](https://judge.hkoi.org/task/M1033) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

n cells numbered 1 to n are all initially locked. At hour i (i = 1 … n), every cell whose number is a multiple of i is toggled. Print the number of cells that are unlocked after n hours. (1 ≤ n ≤ 10,000,000.)

Samples: n = 5 → `2`; n = 10 → `3`.

## Answer

[solution.cpp](solution.cpp). Cell j is toggled once per divisor of j, so it ends unlocked iff j has an odd number of divisors, which happens iff j is a perfect square. The answer is ⌊√n⌋, computed with an integer-corrected square root. Verified against direct simulation for all n ≤ 299; both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
