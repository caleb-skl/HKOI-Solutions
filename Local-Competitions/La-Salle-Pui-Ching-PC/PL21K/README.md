# PL21K — Kario Mart

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL21K). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

The market is the region inside a simple polygon P₂ but outside a simple polygon P₁ (P₁ fully enclosed by P₂, not touching it; N, M ≤ 100 vertices, integer coordinates). A *complete lap* is a simple polygon lying in the market that fully encloses P₁. Find the shortest possible lap length (error tolerance 10⁻⁶).

## Answer

`solution.cpp` (C++17). The shortest lap is a cycle in the visibility graph of the polygons' vertices, where an edge joins two vertices when the segment between them lies in the closed market region (tested by proper-crossing checks against all polygon edges plus midpoint containment on subsegments split at vertices lying on the segment).

Fix an interior point O of P₁ (the centroid of an ear) and shoot a ray from O to P₂. A shortest lap crosses this slit exactly once: if it crossed twice, the arc between two crossings could be replaced by the straight slit segment without lengthening the curve, and the result would still enclose P₁. Crossing is tested against the ray segment extended slightly past P₂'s boundary, which correctly counts laps that run along P₂'s boundary through the hit point (and along P₁'s boundary through its hit point). Hence the answer is the minimum, over all slit-crossing visibility edges e = (a, b), of |e| + dist(a, b) in the visibility graph with all slit-crossing edges removed (Dijkstra per crossing endpoint). A few slit directions are tried until one is generic (no vertex on the slit, at least one crossing edge).

## Verification

Both samples reproduce (24.0; 24.359174 — the convex hull of P₁ with the blocked edge detoured through the outer dent vertex). Also verified: a triangular P₁ in a square (answer = its perimeter), and 30 random convex P₁ inside a large square (answer = P₁'s perimeter each time). A 100+100-vertex stress case runs in 0.07 s.
