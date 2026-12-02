# M1762 Ugly Strings

Source: [HKOI Online Judge — M1762](https://judge.hkoi.org/task/M1762) · File I/O (`ugly.in` / `ugly.out`), 1.0 s, 256 MB.

## Problem

Count the substrings (distinguished by position) of a string S of length L ≤ 10^5 that contain none of M given "ugly" strings (total length ≤ 5×10^5) as a substring.

## Samples

```
S = abcde, patterns bc, cd -> 7
S = abcdabcdab, patterns cd, da -> 17
```

## Answer

[solution.cpp](solution.cpp) — Aho–Corasick over S. For each right end r, let A_r be the largest starting position of any pattern occurrence ending at or before r, obtained from the shortest pattern ending at each position (minimum output length propagated along failure links). Substrings ending at r are ugly iff they start at or before A_r, so the good ones number r − A_r; the answer is the sum over r. Verified against both samples and 200 random cases against naive enumeration.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
