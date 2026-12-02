# M23BD Decision List

Source: [HKOI Online Judge — M23BD](https://judge.hkoi.org/task/M23BD) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

A 1-decision list over N variables (1 ≤ N ≤ 50) has K rules (1 ≤ K ≤ 1000): for X ∈ {0,1}ᴺ, the first rule i with X[A_i] = B_i outputs C_i; if none matches, the output is the default bit D. Find integers W_1..W_N and Z defining an equivalent linear threshold function (output 1 iff Σ W_i X_i + Z ≥ 0) that **minimises** |Z| + Σ|W_i|.

Samples: the list for OR (rules X_i = 1 → 1, default 0) → W = `1 1 1`, Z = −1 (norm 4); the list for AND (rules X_i = 0 → 0, default 1) → W = `1 1 1`, Z = −3 (norm 6).

## Answer

[solution.cpp](solution.cpp). The list partitions the cube into regions (subcubes): region i fixes X[A_j] = 1 − B_j for j < i and X[A_i] = B_i, and the default region fixes all X[A_j] = 1 − B_j; inconsistent regions are empty and dropped. Over a subcube, min and max of W·x + Z have closed forms (fixed-1 variables contribute W_a; free variables contribute min(0, W_a) resp. max(0, W_a)). Writing W_a = u_a − v_a and Z = zp − zn with nonnegative parts turns equivalence into one linear constraint per region and the L1 norm into a linear objective — an LP with 2N + 2 variables, solved by an embedded simplex. The LP optimum equals the real-valued optimum (at an optimum u_a·v_a = 0, so the modelled minima/maxima are exact) and, for these instances, the integer optimum: this was verified against brute force on 300 small lists, against a MILP solver on 60 medium lists, and end-to-end at full size (N = 50, K = 1000), where the program's L1 norm matches the LP lower bound exactly and equivalence is checked region by region. The rounded LP solution is verified exactly before printing; a geometric-weights construction (rule i gets weight 2^(K−i), dominating all later rules) is kept as a never-expected fallback.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
