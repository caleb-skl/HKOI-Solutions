# M0513 Seven

Source: [HKOI Online Judge — M0513](https://judge.hkoi.org/task/M0513) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Given N (1 ≤ N ≤ 777,777,777), count the positive integers ≤ N whose decimal digit sum is divisible by 7. Print the count.

Sample: `77` → `11` (the numbers are 7, 16, 25, 34, 43, 52, 59, 61, 68, 70, 77).

## Answer

[solution.cpp](solution.cpp). Digit DP over (position, digit sum mod 7, tight, started); the all-zero path counts the number 0 (digit sum 0), which is subtracted at the end because only positive integers are counted. Verified against direct counting for all N up to 5,000 in steps; the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
