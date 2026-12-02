# M1511 Wifi Security

Source: [HKOI Online Judge — M1511](https://judge.hkoi.org/task/M1511) · Standard I/O.

## Problem

The statement's prose is scrambled (it even refers to a non-existent third input line), but the two samples pin down the model exactly. The input is two strings: A (length ≤ 20) and B (length ≤ 26). A is the original password P after a rank substitution, and B is the *frequency order* of P — the distinct letters of P sorted by occurrence count descending, ties broken alphabetically. The substitution replaces the letter of rank r in the frequency order of P by the letter of rank r in the frequency order of A. Recover P; if several answers exist output the lexicographically smallest; if none, output `Impossible`.

## Answer

[solution.cpp](solution.cpp). Let G be the frequency order of A. If |B| ≠ |G| or B has a repeated letter, the answer is impossible. Otherwise the substitution is forced: P[i] = B[rank of A[i] in G]. The candidate is accepted iff its own frequency order equals B (this checks all count orderings and tie-breaks); the candidate is unique whenever it exists, so the lexicographic clause never actually bites.

Validated against exhaustive brute force over all candidate passwords on 300 random small instances (0 mismatches). Samples: `aaabb / ba` → `bbbaa`; `wqqqwqwere / rbop` → `brrrbrbopo`.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
