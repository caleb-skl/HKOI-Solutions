# M1813 Counting Good Strings

Source: [HKOI Online Judge — M1813](https://judge.hkoi.org/task/M1813) · Standard I/O, 1.000 s, 256 MB.

## Problem

S consists of 0, 1 and ? (length N). Replace each ? by 0 or 1 to form S′. S′ is *good* if it contains no length-K substring of all 0s or all 1s, and does not contain the given binary string T (length M) as a subsequence. Count the good strings modulo 1,000,000,007. (1 ≤ K ≤ N ≤ 300, 1 ≤ M ≤ 300.)

## Samples

```
5 3 3 / 10?01 / 110   -> 0
5 6 3 / ?11?? / 011001 -> 2   (the good strings are 01100 and 01101)
```

## Answer

[solution.cpp](solution.cpp) — DP over (last bit, current run length, j), where j is the length of the longest prefix of T matched as a subsequence of the prefix built so far — the greedy subsequence automaton: appending bit b advances j exactly when T[j] = b. Runs reaching K are rejected; states reaching j = M are dead (T already appears) and excluded from the final sum. O(N · K · M) states with two transitions each. Verified against both samples and exhaustive enumeration on 200 random small instances (including the K = 1 corner, where the answer is 0).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
