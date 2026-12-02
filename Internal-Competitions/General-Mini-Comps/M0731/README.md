# M0731 Maximum Product

Source: [HKOI Online Judge — M0731](https://judge.hkoi.org/task/M0731) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Given an integer with no zero digits (length < 35) and a number K of multiplication symbols (1 ≤ K < length), insert the K symbols between digits to maximise the product of the K + 1 resulting factors. The answer must be exact. Input: the integer on line 1, K on line 2. Output: the maximum product.

Sample: `12321`, K = 2 → `756` (12 × 3 × 21).

## Answer

[solution.cpp](solution.cpp). Classic DP over prefixes: dp[i][p] = best product using the first i digits in p factors. Exactness needs no big-integer library: every partial product is a product of chunks whose lengths sum to at most 34, so it stays below 10³⁴, far inside unsigned __int128 (max ≈ 1.7 × 10³⁸). Verified against brute-force enumeration of all splits on 60 random short numbers and against an exact Python DP on 34-digit numbers (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
