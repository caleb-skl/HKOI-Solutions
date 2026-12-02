# M2304 Tricks and Traps

Source: [HKOI Online Judge — M2304](https://judge.hkoi.org/task/M2304) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Exactly M operations, each either +P cakes or −Q people (people must stay ≥ 1); afterwards the cakes must split equally among the remaining people, at least one whole cake each. Output any valid split of the operations, or `Impossible`. N, C, M ≤ 10¹⁰; P, Q ≤ 100.

Samples: `7 2 4 2 1` → Possible, `1 3`; `131 77 12 6 9` → Impossible.

## Answer

[solution.cpp](solution.cpp). With y people-operations, D = N − yQ people and A = C + (M−y)P cakes must satisfy D | A, A ≥ D. Eliminating y gives the invariant Q·A − P·D = Q(C + MP) − PN =: K. If K ≠ 0, then D | A forces D | K, so D is a divisor of K (K ≤ ~10¹⁴, factored by trial division) with D ≡ N (mod Q); each candidate is checked directly. If K = 0, then A/D = P/Q for all y, so the answer exists iff Q | P, with y = 0. Verified against brute force over y on random small cases and on the K = 0 family.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
