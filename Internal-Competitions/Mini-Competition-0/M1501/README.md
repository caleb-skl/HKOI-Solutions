# M1501 Valentine Chocolates

Source: [HKOI Online Judge — M1501](https://judge.hkoi.org/task/M1501) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

For exactly N chocolates (N ≤ 2³¹−1), count (a) Rectangular configurations: ordered pairs (r, c) with rc = N (rotation counts as different); (b) Interleaved configurations: pairs (r, c), r, c ≥ 2, whose base grid plus one chocolate in the middle of every four adjacent cells totals N, i.e. rc + (r−1)(c−1) = N.

Samples: 8 → "4 2"; 12 → "6 0".

## Answer

[solution.cpp](solution.cpp). (a) is the divisor count d(N). For (b), 2rc − r − c + 1 = N rearranges to (2r − 1)(2c − 1) = 2N − 1, so the count is d(2N − 1) − 2 (excluding the factor 1 on either side; 0 when N = 1). Trial division to √2N ≈ 65536 is instant. Verified against enumeration for all N < 300 and by an independent divisor recount at N = 2³¹−1.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
