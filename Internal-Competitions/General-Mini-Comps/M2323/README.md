# M2323 A+B or A-B?

Source: [HKOI Online Judge — M2323](https://judge.hkoi.org/task/M2323) · Standard input/output task (C++20)

## Problem

Count the pairs (A, B) with L ≤ B ≤ A ≤ R such that (A+B) | (A−B) == (A+B), where | is bitwise OR — equivalently, every 1-bit of A−B is also a 1-bit of A+B.

Input: one line "L R" with 0 ≤ L ≤ R ≤ 2×10⁹. Output: the count, which can be up to about 2×10¹⁸ (64-bit).

## Sample

Input:
```
5 7
```
Output:
```
5
```
(The valid pairs are (5,5), (6,5), (6,6), (7,6), (7,7); (7,5) fails since 12 | 2 = 14 ≠ 12.)

## Answer

[solution.cpp](solution.cpp) — A bit DP over bits 0..31 with state (c, t, p, q): c is the carry of A+B, t the borrow of A−B, p the borrow of R−A (so A ≤ R iff p ends at 0) and q the borrow of B−L (so B ≥ L iff q ends at 0). Writing a, b for the current bits of A, B and s, d for the bits of A+B, A−B, the condition d = 1 ⇒ s = 1 becomes a per-bit rule: if a == b == v then d = t and s = c, so t = 1 forces c = 1, and the next state is c′ = v, t′ = t; if a ≠ b then d = 1 − t and s = 1 ⊕ c, so t = 0 forces c = 0, and the next state is c′ = c, t′ = b. A state is accepting iff t = p = q = 0 (c free). Verified against the sample and against a naive enumeration of all pairs: every window with R ≤ 120, 300 random windows with R ≤ 2000, and 60 windows of width ≤ 600 just below R = 2×10⁹ — no mismatches.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
