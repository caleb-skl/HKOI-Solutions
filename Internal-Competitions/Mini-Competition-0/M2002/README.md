# M2002 Corona and Movies

Source: [HKOI Online Judge — M2002](https://judge.hkoi.org/task/M2002) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

N services with prices C_i and catalogues over M ≤ 100 movies; Q lists (each ≤ 20 movies): for each, the cheapest single service covering the whole list, or −1. N ≤ 10⁴, Q ≤ 2×10⁴.

Samples: lists answered 1, 20, −1, −1; and 30, 40, 30.

## Answer

[solution.cpp](solution.cpp). Catalogues as 100-bit sets; services scanned in increasing price order so the first covering service is optimal; identical lists memoised. Verified against brute force on random small cases. (Mind the C++ precedence trap: `(cat & need) != need` needs its parentheses — the validator caught the unparenthesised version returning the globally cheapest service for every list.)

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
