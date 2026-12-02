# M1938 Stolen Cards

Source: [HKOI Online Judge — M1938](https://judge.hkoi.org/task/M1938) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams). Author: percywtc. From 2019 Mini Competition III.

## Problem

Cards 1..N (N ≤ 10¹⁸) with M given distinct cards stolen (1 ≤ M ≤ 3×10⁵). Answer Q ≤ 3×10⁵ queries: the k-th smallest remaining card number. Answers are printed space-separated on one line, as in the samples.

Samples: N = 8, stolen {1, 4, 5} → the remaining cards are 2 3 6 7 8; a 100-card sample with the 25 primes stolen → 1 16 100; a large sample with N ≈ 9.9×10¹⁷ and one stolen card.

## Answer

[solution.cpp](solution.cpp). Sort the stolen numbers; for each query, the answer is k + t where t is the number of stolen cards below the answer, found by binary search on t using upper_bound. Verified on all three samples and 150 random small cases against the explicit remaining list.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
