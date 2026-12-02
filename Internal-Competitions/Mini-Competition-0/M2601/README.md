# M2601 Love Color

Source: [HKOI Online Judge — M2601](https://judge.hkoi.org/task/M2601) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0 (2026).

## Problem

Colours are RGB triplets with components 0–255. Each of N criteria (1 ≤ N ≤ 10⁵) gives two colours; a colour satisfies a criterion iff every component lies between the criterion's two corresponding components, inclusive. Count the colours satisfying all N criteria.

Samples: criteria (0,0,0)–(10,10,10) and (5,5,5)–(15,15,15) → `216`; a second sample → `214`.

## Answer

[solution.cpp](solution.cpp). Intersect the per-channel intervals over all criteria; the answer is the product of the three intersection sizes (0 if any is empty). O(N). Both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
