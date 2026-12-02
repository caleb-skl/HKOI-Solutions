# M223B Bad-Psycho

Source: [HKOI Online Judge — M223B](https://judge.hkoi.org/task/M223B) · Standard I/O · Time limit 2.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Given an undirected graph (N, M ≤ 2×10⁵) with a value A_i on each vertex, count the simple cycles that satisfy all of: (1) the cycle has odd length; (2) it contains at least 3 distinct values; (3) measuring distances along the cycle's own edges only, the shortest distance between every pair of vertices with different values is the same constant. Output the count modulo 1,000,000,007.

Sample: two triangles sharing vertex 3, with A = (1, 3, 5, 2, 2) → 1 (only the triangle {1, 2, 3} qualifies; the other triangle has just two distinct values).

## Answer

[solution.cpp](solution.cpp). The three rules force the cycle to be a triangle with pairwise distinct values. Proof: pick one vertex from each of three distinct values; their pairwise cyclic distances all equal some δ, so the three arcs between them lie in {δ, L − δ} and sum to L — an arc of L − δ already forces the sum above L, hence all arcs equal δ and L = 3δ. Any fourth position either has a fourth value (then it must sit at distance δ from the first reference vertex, whose only distance-δ positions are the other two references — impossible) or repeats the first reference's value (then it must be at distance δ from both other references, whose distance-δ position sets meet only in the first reference — so it is that vertex). Thus each value occurs once and L = 3, δ = 1; conversely every distinctly-valued triangle satisfies all three rules. The task therefore reduces to counting triangles with pairwise distinct A values, done in O(M√M) by degree ordering (parallel edges deduplicated and self-loops dropped — neither can belong to a triangle counted as a vertex set). Verified on the sample, 200 random small graphs against literal enumeration of all simple cycles with the three rules applied as printed, a K5 with distinct values (10), and a bare 5-cycle (0).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
