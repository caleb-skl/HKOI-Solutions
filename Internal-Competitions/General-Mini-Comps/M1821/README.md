# M1821 Contest Score

Source: [HKOI Online Judge — M1821](https://judge.hkoi.org/task/M1821) · Standard I/O, 1.000 s, 256 MB.

## Problem

There are K problems in a contest; each can earn a partial score of P or a full score of F (not both). Given N scores S_i, output a 0/1 string marking which S_i are achievable. (1 ≤ N ≤ 10^5, 1 ≤ K ≤ 100, 1 ≤ P, F ≤ 10^9, 0 ≤ S_i ≤ 10^9.)

## Sample

```
9 5 57 100
0 54 57 75 100 114 117 371 471
-> 101011010
```

## Answer

[solution.cpp](solution.cpp) — S is achievable iff S = aP + bF with a, b ≥ 0 and a + b ≤ K. Since K ≤ 100, iterate a = 0..K for each query and check whether the remainder is a nonnegative multiple of F using at most K − a problems. O(NK). Verified against the sample and a set-enumeration brute force on 300 random instances.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
