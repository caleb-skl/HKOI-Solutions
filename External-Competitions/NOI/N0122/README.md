# N0122 - Equation

Source: HKOI Judge — NOI 2001 (External Competitions / NOI). Time limit 10.000 s; memory limit 64 MB.

## Problem

Given n (1 ≤ n ≤ 6), M (1 ≤ M ≤ 150) and pairs (k_i, p_i), count the tuples (x_1, …, x_n) with 1 ≤ x_i ≤ M satisfying k_1·x_1^{p_1} + … + k_n·x_n^{p_n} = 0. The answer is below 2^31.

## Sample

n=3, M=150, terms (1,2), (−1,2), (1,2) — i.e. x_1² − x_2² + x_3² = 0 → `178`.

## Answer

See `solution.py`: meet in the middle — enumerate all partial sums of the first half of the terms (at most M³), count them in a hash map, and match each partial sum of the second half against the count of its negation. Verified on the sample and against direct enumeration on random small cases.

---
Statement summary based on the HKOI Judge task page. Copyright China Computer Federation.
