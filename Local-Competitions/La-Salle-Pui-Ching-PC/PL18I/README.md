# PL18I — Infection

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL18I). Time limit 1.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

A connected graph has N ≤ 10⁵ cities and M ≤ 10⁵ roads. An infection order is a permutation in which every prefix induces a connected subgraph (each new city is a neighbour of an infected one). Given a valid infection order A, find the lexicographically smallest valid infection order that is lexicographically greater than A, or output −1 if none exists.

Samples: star-like graph on {1,2,3,4} with A = 3 1 2 4 → 3 1 4 2; path 1–2–3–4 with A = 4 3 2 1 → −1.

## Answer

`solution.cpp` (C++17). Two facts make this a "next permutation" computation:

- **Every frontier choice is completable.** From any connected infected set S, repeatedly adding any neighbouring city keeps all prefixes connected, and the process can only stall when nothing remains: a component of the remainder with no edge to S would disconnect the graph. So after fixing a prefix, the lexicographically smallest completion is obtained greedily by always taking the smallest frontier city.
- **Rightmost pivot.** Scan the pivot position k from N down to 2, maintaining the frontier of the prefix set S = A₁..A_{k−1} under deletions (each outside city keeps a count of neighbours inside S; an ordered set holds the frontier). The rightmost k whose frontier contains a city larger than A_k determines the answer: keep A₁..A_{k−1}, place the smallest such frontier city, then complete greedily. If no k works, the only remaining possibility is k = 1 (empty prefix, any starting city), which works iff A₁ < N with starting city A₁ + 1.

Total complexity O((N + M) log N).

## Verification

Both samples reproduce. 120 random small connected graphs (N ≤ 7) against brute force over all valid permutations: 0 mismatches.
