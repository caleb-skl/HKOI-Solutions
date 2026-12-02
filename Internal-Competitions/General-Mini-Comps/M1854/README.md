# M1854 Photocards

Source: [HKOI Online Judge — M1854](https://judge.hkoi.org/task/M1854) · File I/O (`photocards.in` / `photocards.out`), 1.000 s, 256 MB.

## Problem

Count the contiguous subsegments of a string of N ≤ 5×10^6 photocards over the first M lowercase letters (2 ≤ M ≤ 26) in which every kind occurs the same number of times. (The page's opening sentence describes a different coupon-collector expectation task; the counting task in the body and both samples are what is implemented.)

## Samples

```
14 6 / abcdefabedcfba -> 8
10 2 / ababababab -> 25
```

## Answer

[solution.cpp](solution.cpp) — A subsegment is balanced iff the prefix-difference vectors (pref[c] − pref[0])_{c≥1} at its two ends agree. Instead of materialising the vectors, keep a 64-bit rolling hash H = Σ_c pref[c]·R_c with fixed random R_c, made invariant under adding the same amount to every count by setting R_0 = −(R_1 + … + R_{M−1}); H updates in O(1) per character, and balanced subsegments are exactly the equal-H prefix pairs, counted by sorting (a hash collision between different difference vectors has probability ~N²/2^65). Verified against both samples and an O(N²) exact reference on 200 random strings.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
