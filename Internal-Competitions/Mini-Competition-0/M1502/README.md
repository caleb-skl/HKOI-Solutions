# M1502 Valentine Dinner

Source: [HKOI Online Judge — M1502](https://judge.hkoi.org/task/M1502) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

N original dish names; each Valentine's menu name is one original with extra decorative words inserted (original words keep their order; capitalisation may change). For each Valentine's name, output the original's label, one per line. The match is guaranteed unique. N ≤ 50, names ≤ 80 characters.

Samples: all three pretests reproduce (2/1; 3/2/1; 4/2/1/3/5).

## Answer

[solution.cpp](solution.cpp). A Valentine's name matches an original iff the original's word sequence is a subsequence of the Valentine's word sequence, compared case-insensitively (Sample 3's "Angel" → "angel" confirms case-insensitive matching in the general case). Word-level two-pointer check for each pair.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
