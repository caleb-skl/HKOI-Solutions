# M0643 String Factoring

Source: [HKOI Online Judge — M0643](https://judge.hkoi.org/task/M0643) · Standard I/O · Time limit 2.000 s · Memory limit 256 MB.

## Problem

A string S (capital letters, length 1–380) can be factored by replacing two or more consecutive identical substrings A by (A) raised to the number of recurrences; factorings may nest. The weight of a factoring is its number of characters, excluding parentheses and exponents. Print the minimum possible weight (a "maximal factoring" in the statement's terminology). Examples: POPPOP factors as (POP)² with weight 3; ABABA as (AB)²A or A(BA)², weight 3.

Samples: `PRATTATTATTIC` → `6`; `GGGGGGGGG` → `1`; `BABBABABBABBA` → `6`.

## Answer

[solution.cpp](solution.cpp). Interval DP over substrings: f[l][r] is the minimum of f[l][m] + f[m][r] over split points m, and of f[l][l+p] over periods p of the substring with (r−l) = k·p, k ≥ 2 — factoring one period block and raising it to the k-th power. O(n³) at n = 380 is comfortable. Verified against an exhaustive factoring enumerator on 90 random short strings over 2- and 3-letter alphabets; all samples reproduce (sample 1 needs the nested form PR + (A(T)²)³ + IC).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
