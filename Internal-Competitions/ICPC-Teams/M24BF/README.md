# M24BF From Programming with Love

Source: [HKOI Online Judge — M24BF](https://judge.hkoi.org/task/M24BF) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

A passage has N lines (1 ≤ N ≤ 26), each of length 1..50 over lowercase letters, spaces and semicolons, with no leading or trailing spaces. By adding and/or deleting characters (no substitutions; line breaks cannot change), each line must be decrypted into a declaration `int <name>;` — the literal `int`, exactly one space, a non-empty name of lowercase letters, exactly one semicolon — and the variable names must be **pairwise distinct**. Minimise the total number of added/deleted characters.

Samples: `interval`, `scheduling;` → 6 (decrypt to `int erval;` and `int scheduling;`). `inter;`, `inter;`, `going;`, `int going;`, `intgoing;` → 9: ignoring distinctness the lines would cost 1+1+4+0+1 = 7 (names er, er, g, going, going), and distinctness forces +1 on the er pair and +1 on the going pair, e.g. names er, err, g, gong, going.

## Answer

[solution.cpp](solution.cpp). For one line, cost(w) = |S| + |T| − 2·LCS(S, T) with T = `int ` + w + `;`; a small automaton DP over S (how much of `int ` is matched — target characters may be skipped freely —, in-name, `;` matched, has-name flag) yields the line's minimum cost. The names a line may use in an optimal global assignment are then pinned down exactly: if the no-name-letter case achieves the minimum, every single letter is an optimal name; otherwise the optimal names are precisely the strings emitted by optimal paths of the automaton DP, enumerated as distinct strings (capped at N) over the optimal-edge DAG, and if there are m < N of them, one-letter extensions of an optimal name (each costing exactly mincost + 1) fill the set. In both cases every name outside the kept set has at least N kept names no more expensive, so an exchange argument guarantees an optimal assignment using only kept names; a min-cost max-flow over lines × kept names gives the answer. Verified on both samples, on 120 random small cases and collision-heavy cases against a pool brute force, and on full-size random and identical-line instances (26 × 50) for performance.

Note: a first research pass missed the pairwise-distinctness rule entirely and reported wrong constraints (N ≤ 2000); the statement above is from a focused re-read. Without distinctness the second sample would be 7, not 9.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
