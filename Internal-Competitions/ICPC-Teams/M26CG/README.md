# M26CG Game of XOR

Source: [HKOI Online Judge — M26CG](https://judge.hkoi.org/task/M26CG) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Given N, M ≤ 3×10⁵ and M constraints A[L] ⊕ A[L+1] ⊕ … ⊕ A[R] = X (values in [0, 2³⁰)), find any array A satisfying all of them (each entry also in [0, 2³⁰)), or report that none exists. Output "Yes" and the array, or "No".

Samples: `4 2 / 1 2 3 / 2 4 4` → Yes with e.g. `1 2 4 2`; adding the constraint `2 4 5` makes it No.

## Answer

[solution.cpp](solution.cpp). With prefix xors P[0] = 0, P[i] = A[1] ⊕ … ⊕ A[i], each constraint becomes P[R] ⊕ P[L−1] = X — a weighted xor equation on N+1 vertices, solved with a disjoint-set union storing xor distance to the root. A contradiction gives "No"; otherwise setting every root to 0 yields all P[i] (xors of X values, hence < 2³⁰), and A[i] = P[i] ⊕ P[i−1]. Verified on 300 random instances against an independent satisfiability check plus direct substitution of the produced array.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
