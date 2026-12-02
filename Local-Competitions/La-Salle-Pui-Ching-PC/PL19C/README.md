# PL19C — camelCaseCounting

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL19C). Time limit 1.200 s, memory 1024 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Given a valid camel-case string S with |S| ≤ 10⁶, count the distinct substrings of S that are themselves valid camel-case writings.

Samples: ease → 9; camelCaseCounting → 130; oMG → 3.

## Answer

`solution.cpp` (C++17). A string is a valid camel-case writing iff its first letter is lowercase: the first word starts lowercase, and every capital letter simply starts a new word (one-letter words are allowed, e.g. "oMG" = "o m g"). So the task is to count distinct substrings whose first character is lowercase. Build the suffix array (radix-sort doubling) with Kasai LCPs: the suffix starting at p contributes (n − p) − lcp distinct substrings, all beginning with S[p]; sum the contributions of suffixes starting at lowercase positions.

## Verification

All three samples reproduce. 120 random valid camel-case strings (length ≤ 14) against naive distinct-substring enumeration: 0 mismatches.
