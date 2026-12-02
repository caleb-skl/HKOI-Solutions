# M0932 String Rotation

Source: [HKOI Online Judge — M0932](https://judge.hkoi.org/task/M0932) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

A rotation moves the first character of a string to its end. Given strings S and T (capital letters, length ≤ 500,000), print every K with 1 ≤ K < |S| such that K rotations turn S into T, one per line in ascending order; print −1 if there is none. Note K = 0 is never reported, even when S = T.

Samples: S = ABCDE, T = EABCD → `4`. S = T = AAAA → `1`, `2`, `3`.

## Answer

[solution.cpp](solution.cpp). The valid K are exactly the occurrences of T in S + S at positions 1 … |S| − 1, found in linear time with KMP. Different lengths give −1 immediately. Verified against naive rotation checks on 100 random strings (0 mismatches); both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
