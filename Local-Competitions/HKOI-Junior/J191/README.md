# J191 Alice and Wings

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J191). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On day i the restaurant receives B + iA wings in total; they are packed into packs of M and the remainder W_i = (B + iA) mod M is taken home. Given the observed W_1, W_2, W_3 (each ≤ 3×10⁸), find A, B, M with 0 ≤ A, B < M consistent with the observations, with M as small as possible, or report that no solution exists.

## Answer

Any solution must have M > max(W_i), so writing A = (W_2 − W_1) + e_1 M = (W_3 − W_2) + e_2 M, the wrap counts e_i are forced: e_i = 0 when the corresponding difference is non-negative and 1 otherwise, because the differences are smaller than M in absolute value. With D = (W_2 − W_1) − (W_3 − W_2), consistency requires (e_2 − e_1)·M = D. If D = 0, then M = max(W_i) + 1 works and is clearly minimal. If D ≠ 0, then M = |D| is the only candidate; it is feasible exactly when it exceeds max(W_i) and the sign condition holds. Finally B = (W_1 − A) mod M.

Validation: all seven samples reproduce (including "No solution" for 2 6 9, where D = 1 forces M = 1 ≤ max W), and 300 random small triples agree with a brute-force search over all M, A, B, including the minimality of M. Nothing was submitted to the judge; solutions are written and tested locally only.
