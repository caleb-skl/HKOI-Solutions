# M2631 Message Recovery

Source: [HKOI Online Judge — M2631](https://judge.hkoi.org/task/M2631) · Time limit: 1.000 s · Memory limit: 512 MB

## Problem

Alice receives a message A of N integers, each in [0, V). She implements `alice(K, V, N, A)` (C++20), returning an array B of length M of her choice (M ≤ 300) with entries in [0, V). Charlie intercepts B and replaces at most K of its entries by −1, in place — positions are preserved and there is no reordering. Bob receives the modified array and implements `bob(K, V, M, B)`, which must return the original message A exactly. The two functions run in separate processes and share no state; each is called at most 5,000 times per run. The score depends only on M (see Constraints), provided Bob always recovers A.

Worked example from the page: alice(1, 101, 5, [12, 34, 56, 78, 90]) may return [12, 34, 56, 78, 90, 42], and bob(1, 101, 6, [12, 34, 56, −1, 90, 42]) returns [12, 34, 56, 78, 90]. (The page notes its example messages are not necessarily meaningful.)

## Sample grader

Input: K, V, N on the first line; the N entries of A on the second. Output: Alice's returned B on one line, then Bob's returned array on the next line.

## Samples

Input:
```
1 101 5
12 34 56 78 90
```
Output:
```
12 34 56 78 90 42
12 34 56 78 90
```

Input:
```
2 101 5
12 34 56 78 90
```
Output:
```
12 34 56 78 90 42 42
12 34 56 78 90
```

## Constraints

K ∈ {1, 2}; V ∈ {2, 101}; 1 ≤ N ≤ 100. Subtask 1 (20 pts): K = 1, V = 2. Subtask 2 (20 pts): K = 1, V = 101. Subtask 3 (60 pts): K = 2, V = 101. Scoring by M (a subtask's score is the minimum over its cases): subtasks 1–2: M ≤ N+1 → 20; M = N+2 → 16; N+2 < M ≤ 2N → 8; larger → 0. Subtask 3: M ≤ N+2 → 60; M = N+3 → 48; N+3 < M ≤ N+10 → 36; N+10 < M ≤ 2N+1 → 24; up to 3N → 12; larger → 0.

## Answer

[solution.cpp](solution.cpp) — Reed–Solomon style parities achieve the optimal M = N + K, i.e. full score in every subtask. For K = 1, append p = (−ΣA) mod V so the total of B is 0 mod V; one erasure is the negated sum of the surviving entries (for V = 2 this is a parity bit). For K = 2 over GF(101), append two parities making both syndromes vanish — Σ B[i] = 0 and Σ B[i]·w_i = 0 — where position i has weight w_i = i for i ≤ 100 and position 101 (which occurs when N = 100) plays the role of the point at infinity with parity-check column (0, 1), i.e. the extended Reed–Solomon code of length 102. Any two erasures give Bob a 2×2 system over GF(101) with nonzero determinant. Verified exhaustively: for K = 1 (both V) and K = 2, random messages of lengths up to 100 were recovered under every possible erasure pattern (26,624 cases, including all pairs touching position 101 at N = 100).

A note on sources: an early automated reading of this page reported that Charlie also shuffles B. That is wrong — the page contains no shuffle, permutation or reordering of any kind (the word does not appear), and the worked example keeps surviving entries in their original positions. A second, careful reading confirmed the erasure-only channel described above.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
