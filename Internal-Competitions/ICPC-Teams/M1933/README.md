# M1933 Almost Complete Graph

Source: [HKOI Online Judge — M1933](https://judge.hkoi.org/task/M1933) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

The complete graph on N nodes (1 ≤ N ≤ 100) with D given pairs (0 ≤ D ≤ 20) removed. Count the induced subgraphs that are exactly one edge short of complete — i.e. contain exactly one of the missing pairs and no other — modulo 1,000,000,007.

Samples: N = 5 with missing pairs (2, 5) and (3, 4) → 12; N = 4, D = 0 → 0.

## Answer

[solution.cpp](solution.cpp). Vertices untouched by any missing pair are free and contribute a factor 2^F. For each missing pair (a, b), the other chosen special vertices must avoid all neighbours of a and b in the missing graph and form an independent set in what remains (at most 19 edges), counted by inclusion–exclusion over those edges. Summing over the D pairs and multiplying by 2^F gives the count. Verified on the samples and 120 random small instances against subset brute force.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
