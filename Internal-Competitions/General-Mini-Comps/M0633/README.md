# M0633 Children's Game

Source: [HKOI Online Judge — M0633](https://judge.hkoi.org/task/M0633) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Given N positive integers (N ≤ 50, each < 10²⁰), permute them and concatenate their decimal representations to form the largest possible integer. Print that integer.

Samples: `123 124 56 90` → `9056124123`; `123 124 56 90 9` → `99056124123`; `9 9 9 9 9` → `99999`.

## Answer

[solution.cpp](solution.cpp). Sort the numbers as strings with the comparator "a before b iff a+b > b+a" (concatenation comparison) — the classic exchange argument shows this ordering is optimal. The numbers have up to 20 digits, so they are kept as strings throughout. Verified against brute-force permutation search on 60 random cases; all samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
