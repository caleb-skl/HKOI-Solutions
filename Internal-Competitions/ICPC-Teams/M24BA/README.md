# M24BA Astonishing Range Query

Source: [HKOI Online Judge — M24BA](https://judge.hkoi.org/task/M24BA) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

For a positive integer i, write it in decimal and let f(i) be the number of its non-empty subsequences (distinguished by index set, so "112" has two subsequences "12") whose first digit is not '0' and whose value lies in [X, Y]. Given L, R, X, Y — each a positive integer below 10⁵⁰⁰, i.e. up to 500 digits, with L ≤ R and X ≤ Y — compute Σ_{i=L}^{R} f(i) modulo 1,000,000,007.

Samples: `103 103 3 13` → 3; `93 103 3 13` → 23; `12 34 56 78` → 0; `12345678987654321 1234567890987654321 1234 54321` → 619443309.

## Answer

[solution.cpp](solution.cpp). With F(B) = Σ_{i≤B} f(i), the answer is F(R) − F(L−1), and F(B) counts pairs (i, t) with i ≤ B and t a subsequence of str(i) satisfying X ≤ t ≤ Y. A digit DP over the digits of B builds i and t simultaneously: state (position, tight, started, |t| capped at 501, lex comparison of t against X, lex comparison against Y). Since t has no leading zero, its digit count is |t|, so length plus the two lexicographic flags decide X ≤ t ≤ Y exactly. One implementation subtlety matters: tight states must be memoised as well — within one F(B) the bound's suffix is fixed, so the state fully determines the subproblem, and the skip/take branching otherwise recomputes tight states exponentially often (a 500-digit worst case runs in well under a second with full memoisation). Verified on all four samples and against index-subset brute force on 75+ random ranges, including ranges near 10¹⁰ and edge cases (L = 1, X = 1, Y with 30 digits).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
