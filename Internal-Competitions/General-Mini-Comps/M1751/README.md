# M1751 Normal Permutations

Source: [HKOI Online Judge — M1751](https://judge.hkoi.org/task/M1751) · Standard I/O, 1.0 s, 256 MB. (Task from the 2016 USP Try-outs, used under fair use per the page footer.)

## Problem

A permutation of (1, …, N) is *lucky* if its longest increasing subsequence (LIS) has length exactly 3, *unlucky* if exactly 4, and *normal* otherwise. Count the normal permutations modulo 1e9+7. N ≤ 60.

## Samples

```
1 -> 1        2 -> 2        3 -> 5        4 -> 14
```

## Answer

[solution.cpp](solution.cpp) — The answer is #{LIS ≤ 2} + N! − #{LIS ≤ 4}. By the Robinson–Schensted correspondence, #{LIS ≤ k} = Σ (f^λ)² over all partitions λ of N with first row λ_1 ≤ k, where f^λ = N! / (product of hook lengths). Only partitions with parts ≤ 4 are needed; at N = 60 there are just a few thousand, enumerated by row-length multiplicities, with factorials and modular inverses modulo the prime 1e9+7 (which exceeds all hook lengths). Verified against all samples and against brute-force enumeration of all permutations for N ≤ 8.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
