# M0533 Multiple

Source: [HKOI Online Judge — M0533](https://judge.hkoi.org/task/M0533) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Given N (1 ≤ N ≤ 100,000) and M distinct digits (one per input line), print the smallest positive multiple of N whose decimal representation uses only those digits — or 0 if none exists. The multiple may be very long.

Samples: N=22, digits {7, 0, 1} → `110`; N=2, digits {1} → `0`.

## Answer

[solution.cpp](solution.cpp). BFS over remainders mod N: start from each allowed nonzero digit, append digits in ascending order; the first time remainder 0 is reached, parent pointers give the answer — fewest digits, and lexicographically (hence numerically) smallest among those. If remainder 0 is unreachable, print 0. The answer can have up to N digits and is built as a string. Verified against increasing-order candidate enumeration on 50 random small instances (exact wherever the enumeration reaches the answer; claimed answers otherwise checked for divisibility and digit validity). Both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
