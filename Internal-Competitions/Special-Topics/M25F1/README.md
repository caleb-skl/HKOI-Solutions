# M25F1 Combo

Source: [HKOI Online Judge — M25F1](https://judge.hkoi.org/task/M25F1) · Function task, C++20 only · Time limit 1.000 s · Memory limit 256 MB · Special Topics.

## Problem

A hidden string S of length N (1 ≤ N ≤ 2000) over {A, B, X, Y} must be returned by `std::string guess_sequence(int N)`. The only probe is `int press(std::string p)` (0 ≤ |p| ≤ 4N), which returns the largest L such that the prefix of S of length L occurs as a substring of p. At most 8000 calls; the score rewards few calls (full subtask-2 marks need q ≤ N + 2). The grader is not adaptive. Sample: S = ABXYY is recovered in the printed example with 8 calls.

## Answer

[solution.cpp](solution.cpp) — build S one character at a time from the known prefix P. A single-candidate query press(P + x) is always decisive, because P + c can occur in P + x only at position 0. To halve the calls, first try a pair query T = P + x + P + y — but only after checking by direct substring search that no P + c occurs in T away from the two block starts (periodic prefixes can create such spurious occurrences); then press(T) > |P| iff the next character is x or y, and one single-candidate query settles it either way. If no pair ordering is clean, a clean triple query or plain single-candidate queries are the fallback. Validated against a mock grader on 136 strings (random and adversarial periodic ones, up to N = 2000): every string recovered, and the worst case seen is exactly q = 2N calls, inside the q ≤ 2N + 1 scoring band (25 of 95 for subtask 2) — the N + 2 band would need the subtler one-call-per-character encoding.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
