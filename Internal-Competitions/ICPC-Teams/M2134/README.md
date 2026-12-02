# M2134 Easy Maths Problems

Source: [HKOI Online Judge — M2134](https://judge.hkoi.org/task/M2134) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams). From 2021 Mini Competition III.

## Problem

Each of N questions (1 ≤ N ≤ 1000, total length ≤ 10⁵) is an equation over single digits and "?" placeholders, built from +, −, * and parentheses. Count the fillings of the "?"s (each an independent digit) for which the equation holds when evaluated with the usual precedence (parentheses first, then *, then +/−, left-associative) AND every intermediate result, including the literals, lies in 0..9. Answers are modulo 1,000,000,007, one per line.

Sample: "2+?=4", "?*?=6", "0*?=5" → 1, 4, 0.

## Answer

[solution.cpp](solution.cpp). Filed from the holding area, where it was solved on 29 Nov 2026 before this task's group placement was known; the statement was re-verified against the live page on 30 Nov 2026 (identical across six loads). Each side is parsed with the printed precedence; every subexpression maps to a 10-vector of filling counts per value (out-of-range results are dropped, which is exactly the students' restriction), and the answer is the dot product of the two sides' vectors. Note the left-associativity matters: 3*4*0 is invalid (3*4 = 12 first) while 0*3*4 is fine. Re-validated here on the sample and 40 random small expressions against brute-force enumeration of all fillings.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
