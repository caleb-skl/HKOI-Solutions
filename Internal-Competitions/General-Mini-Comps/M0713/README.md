# M0713 Cream Soda

Source: [HKOI Online Judge — M0713](https://judge.hkoi.org/task/M0713) · Standard I/O · Time limit 5.000 s · Memory limit 256 MB.

## Problem

John has N coins with given reflectiveness values; the suitable coin is the middle one when all coins are sorted by reflectiveness. Print its reflectiveness. Input: N (1 ≤ N ≤ 5,000,000), then N integers in [0, 2³¹ − 1], one per line.

Sample: 5 coins 5, 6, 7, 8, 9 → `7`.

## Answer

[solution.cpp](solution.cpp). This is the median; `nth_element` finds it in O(N) time and 20 MB. The story guarantees an odd number of coins, but the printed input bound does not require it; for an even count (undefined by the statement) this solution prints the lower of the two middle values. Verified against sorted medians on 40 random odd-sized instances (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
