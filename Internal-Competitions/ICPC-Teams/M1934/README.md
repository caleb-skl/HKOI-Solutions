# M1934 Offline Ranking

Source: [HKOI Online Judge — M1934](https://judge.hkoi.org/task/M1934) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Find the rank of K in [1..N] under lexicographic (dictionary) order of decimal representations, where N can have up to about a million digits (1 ≤ N ≤ 10^1000000, 1 ≤ K ≤ N). The rank is 1 plus the number of integers in [1..N] lexicographically smaller than K.

Samples: (100, 2) → 13; (123456, 1) → 1; (999999, 123456) → 26066; two large samples (23-digit and 36-digit N) are reproduced in the validation script; (98765432109876543210, 10000000000000000020) → 42; when K is the lexicographic maximum the rank equals N.

## Answer

[solution.cpp](solution.cpp). Numbers below K are split by their first differing position i: they share K's length-i prefix, take a smaller digit d, then anything. For a prefix P of length l, the count of x ≤ N starting with P takes only three values depending on P versus the length-l prefix of N: R_{L−l+1}, R_{L−l} + Nsuf + 1, or R_{L−l}, where R_m is the repunit of m ones, L = len(N) and Nsuf is N's suffix after l digits. The K-versus-N prefix comparison is settled by their first differing digit, so every position contributes a multiple of one or two repunits (plus at most one suffix term); repunit sums are evaluated by suffix sums over digit positions, making the whole algorithm O(L) in time and memory. Verified on all six samples, 60 random small cases against explicit sorting, and 40 random cases up to 60 digits against an independent big-integer reference.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
