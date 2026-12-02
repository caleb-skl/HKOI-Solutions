# M0924 Time Crisis

Source: [HKOI Online Judge — M0924](https://judge.hkoi.org/task/M0924) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Given a positive integer N (no leading zeros) and K, swap two digits of N exactly K times; every intermediate result must not have a leading zero. Print the maximum final value, or `Time to leave` if exactly K valid swaps cannot be performed. (1 ≤ N ≤ 100,000, so at most 6 digits; 1 ≤ K ≤ 10.)

Samples: `342 2` → `423`; `10 2` → `Time to leave`; `321 1` → `312`.

## Answer

[solution.cpp](solution.cpp). With at most 6 digits there are at most 720 distinct strings, so BFS by swap count: from each string at level t, all swaps of two distinct positions that do not create a leading zero give level t + 1; the answer is the largest string at level K (all strings have the same length, so lexicographic order is numeric order), or `Time to leave` when a level is empty. Two statement gaps, resolved and recorded: a swap exchanges two distinct *positions* — Sample 2 proves swapping a digit with itself does not count ("10" with K = 2 must be impossible, and its only positional swap makes "01") — while swapping two *equal* digits at distinct positions does count and leaves the string unchanged. Verified against an independent BFS on 200 random cases (0 mismatches); all three samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
