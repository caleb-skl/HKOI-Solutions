# M0823 Bipartite Numbers

Source: [HKOI Online Judge — M0823](https://judge.hkoi.org/task/M0823) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

A bipartite number has exactly two distinct decimal digits: some copies of s (s ≠ 0) followed by some copies of t. Given a public key P (a single integer, 1 ≤ P ≤ 99,999), find the smallest bipartite number that is greater than P and a multiple of P, and print `P: m s n t`, where m is the count of digit s and n the count of digit t in that number.

Samples: `125` → `125: 1 5 2 0` (500 = 4 × 125). `17502` → `17502: 4 7 4 8` (77778888 = 4444 × 17502).

## Answer

[solution.cpp](solution.cpp). A bipartite number is B = s·R_m·10ⁿ + t·R_n with R_k = (10ᵏ − 1)/9. With R_k and 10ᵏ precomputed modulo P, each triple (m, n, s) leaves a linear congruence for t ∈ {0,…,9} ∖ {s}, solved in O(1) via gcd and a modular inverse. Total lengths L = m + n are tried in increasing order; within a length, all valid candidates are compared as digit strings (equal lengths compare lexicographically), with the extra condition B > P when L equals the number of digits of P. A solution always exists (a repunit multiple of the part of P coprime to 10, padded with zeros), and the residue density keeps L small in practice — every key near the 99,999 cap tested solves within 90 digits in milliseconds. Verified against brute-force minimality for all P from 1 to 150 and for validity (bipartite, > P, divisible by P) on 60 random larger keys; both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
