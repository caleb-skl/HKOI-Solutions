# NP2512 — 道路修復 (road)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2512). CSP-S 2025. Time limit 1.000 s, memory 512 MB. File I/O: read from road.in, write to road.out. (The problem statement is © China Computer Federation.)

**Variant note.** The judge page rotated between two versions during research on 1 Dec 2026. Loads 1–3 showed a **Variant A** (n, m, k up to 10^5, all costs positive, an extra requirement that at least one road be repaired, and property A meaning c_j ≤ 100). From load 4 onward (stable) the page showed **Variant B** below; this archive implements Variant B. The sample (answer 13) is identical in both variants.

## Problem (Variant B)

n ≤ 10^4 cities are connected by m ≤ 10^6 repairable roads (u, v, w); there are k ≤ 10 towns. Urbanising town j costs c_j; building a road from town j to city i costs a_{j,i}; a town can only be used (as an intermediate node) if urbanised. The original road graph connects all cities. Find the minimum total cost of making all cities mutually connected.

## Answer

`solution.cpp` (C++20). Only edges of the roads-only MST can appear in an optimal solution: any other road is a maximum-weight edge on the cycle it forms with MST roads (cycle property), and that cycle exists whatever towns are added — so non-MST roads are discarded once. With k ≤ 10, enumerate all 2^k subsets S of urbanised towns; for each, run Kruskal over a single globally sorted edge list (MST road edges plus all town edges), skipping towns outside S, and add Σ_{j∈S} c_j. The minimum over subsets is the answer.

## Verification

The sample reproduces (13: roads 4–3 and 4–2, town 1 urbanised, links to cities 1 and 3). Random small instances match a brute-force MST over the full road set for every town subset.
