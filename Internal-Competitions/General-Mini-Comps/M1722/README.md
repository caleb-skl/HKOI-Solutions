# M1722 Least Digit Sum Multiple

Source: [HKOI Online Judge — M1722](https://judge.hkoi.org/task/M1722) · Standard I/O, 1.0 s, 256 MB.

## Problem

Given a positive integer N ≤ 10^5, find the smallest positive multiple of N with the least possible digit sum.

## Samples

```
2 -> 10        13 -> 1001        19 -> 1000000001
287 -> 1011101        4649 -> 1111111
```

## Answer

[solution.cpp](solution.cpp) — Dijkstra over residues mod N, where appending a digit d is an edge r → (10r + d) mod N with cost d. A string's key is (digit sum, length, the string itself); this key is isotone under appending a digit (the sum cannot decrease, the length grows, and lex order is preserved between equal-length prefixes), so Dijkstra's settling order is valid for the full key and the first settling of residue 0 yields the least digit sum and, among those, the smallest value. Candidate strings are stored as parent pointers into the settled-state tree — a trie in which each state's string is its root path — so two candidates are compared by LCP, which equals LCA depth and is answered with binary lifting. The search starts from a virtual empty root with digits 1–9. Verified against all five samples and against brute-force enumeration of multiples for all N ≤ 60 whose answer is below 3×10^6 (47 values, all matching; the other 13 answers exceed the brute-force bound).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
