# M2211 Irreducible Fractions

Source: [HKOI Online Judge — M2211](https://judge.hkoi.org/task/M2211) · Standard I/O task (no language restriction). Time limit 1.000 s, memory 256 MB.

## Problem

Given N and M, find the M-th smallest irreducible fraction between 0 and 1 inclusive whose denominator is at most N — that is, the M-th term (1-indexed) of the Farey sequence of order N, which starts with 0/1 and ends with 1/1. Output it as `p/q`.

Constraints: 1 ≤ N ≤ 5×10^5; 1 ≤ M ≤ 1 + Σ_{b=1}^{N} φ(b) (the total number of such fractions, ≈ 7.6×10^10 at N = 5×10^5 — far too many to enumerate).

## Sample

Input:
```
4 5
```
Output:
```
2/3
```
(The Farey sequence of order 4 is 0/1, 1/4, 1/3, 1/2, 2/3, 3/4, 1/1; the 5th term is 2/3.)

## Answer

[solution.cpp](solution.cpp) — Count Farey fractions ≤ x = u/v by Möbius inversion of the condition gcd(a, b) = 1:

count(x) = 1 + Σ_{d=1}^{N} μ(d) · F(⌊N/d⌋), where F(K) = Σ_{k=1}^{K} ⌊k·u/v⌋

(the leading 1 counts 0/1). F is an AtCoder-style `floor_sum` in O(log); grouping the O(√N) distinct values of ⌊N/d⌋, with Mertens prefix sums of μ as group weights, makes one count cost O(√N log) after a linear sieve for μ up to N.

Two distinct Farey fractions differ by |ad − bc|/(bd) ≥ 1/N², so the M-th fraction is the unique one in the half-open interval ((s−1)/N², s/N²], where s is the least integer with count(s/N²) ≥ M — found by binary search over s ∈ [0, N²]. It is then recovered directly: for each denominator b ≤ N take the largest a ≤ b·s/N² with gcd(a, b) = 1 (decrementing a; the gaps are tiny) and keep the largest a/b by cross-multiplication in `__int128`. For the true denominator this yields the fraction itself; every other candidate is a Farey fraction ≤ s/N² outside the interval, hence smaller. The case M = 1 gives s = 0 and the answer 0/1.

Testing: the sample matches; exhaustive comparison against naive Farey generation for all N ≤ 60 and every valid M (23,051 cases) and 120 random cases with N ≤ 3000 — all exact. At N = 5×10^5 the worst tested M values (first, middle, last two terms) each run in ~0.06 s of CPU time on a throttled VM.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
