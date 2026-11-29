# M2642 Rollercoaster Tycoon

Source: [HKOI Online Judge — M2642](https://judge.hkoi.org/task/M2642) · Time limit: 3.000 s · Memory limit: 1024 MB

## Problem

Alice holds a message A: a string of length N over {U, D} with exactly N/2 U's and N/2 D's (a balanced string — it need not be a correct bracket sequence and may dip below ground level). She implements `alice(N, A)` (C++20, file `rollercoaster.cpp`), which must return a string B of length exactly M = N + 20 that is a correct bracket sequence (Dyck word): equal numbers of U and D, and every prefix has at least as many U's as D's. Bob, in a separate process with no shared state, implements `bob(N, B)`, which must return exactly A. Each function is called at most 50 times per run.

## Sample grader

Input: N, M, then the string A. Output: Alice's returned B, then Bob's returned string.

## Samples

Input:
```
8 10
DUUDDUDU
```
Output:
```
UUDUDDUDUD
DUUDDUDU
```

Note on the sample: the page itself remarks that the example B is "not necessarily meaningful". Its length (10) also contradicts the stated rule M = N + 20 (= 28 here); M = N + 2 would make the task impossible for N ≥ 6, since there are fewer Dyck words of length N + 2 (Catalan(N/2 + 1)) than balanced strings (C(N, N/2)). The archived solution follows the stated rule M = N + 20, for which Catalan(N/2 + 10) ≥ C(N, N/2) holds at every N in range; on the sample input it produces a valid Dyck word of length 28 from which Bob recovers DUUDDUDU exactly.

## Constraints

2 ≤ N ≤ 360,000, N even; M = N + 20. The 25 test cases fix N = 18, 36, 36, 60, 60, 90, 120, 180, 240, 300, 450, 750, 1500, 3000, 6000, 12000, 18000, 24000, 30000, 45000, 60000, 90000, 120000, 240000, 360000 respectively.

## Answer

[solution.cpp](solution.cpp) — A rank/unrank bijection: rank A among all balanced strings of length N (lexicographic), then output the Dyck word of length N + 20 with the same rank; Bob ranks B and un-ranks the balanced string. Path counts use the reflection principle, f[n][b] = C(n, (n+b)/2) − C(n, (n+b)/2 − b − 1) for paths from height b to 0 in n steps that never go negative, and all binomials are maintained incrementally with a small hand-rolled big-natural type (only multiplication/division by small integers is needed). Verified exhaustively for all balanced strings of lengths 2, 4, 6, 8 and on random strings up to length 2000 (round trip exact, B always a valid Dyck word of length N + 20). The running time is O(N^2) limb operations, so this reference implementation is practical for the smaller cases (up to a few tens of thousands) but too slow for the largest ones.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
