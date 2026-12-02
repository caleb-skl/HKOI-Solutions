# PL22D — Delivery

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL22D). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

The "inconvenience" of a house is its eccentricity in a connected undirected graph — the greatest shortest-path distance to any other house. Given X and Y (1 ≤ X, Y ≤ 100), construct a connected graph with 2 ≤ N ≤ 1000 whose largest inconvenience is X and smallest is Y, or output −1 if none exists.

## Answer

`solution.cpp` (C++17). Radius ≤ diameter ≤ 2·radius holds for every connected graph (the second inequality by the triangle inequality through a centre vertex), so a graph exists only if Y ≤ X ≤ 2Y. That condition is also sufficient: take a cycle of length 2Y — every vertex has eccentricity exactly Y within the cycle — and attach a path of length X − Y to one cycle vertex c. The path end is at distance (X − Y) + Y = X from c's antipode, giving diameter X; c has eccentricity max(Y, X − Y) = Y, every other cycle vertex has its antipode at distance Y, and path vertices are farther still from c's antipode, so the radius is exactly Y. Small cases: X = Y = 1 is a single edge; X = 2, Y = 1 is a path of 3 vertices (a 2-cycle is not a simple graph).

Note: the judge's printed explanation for sample 1 lists house 4's inconvenience as 2; recomputing from the printed edges gives 3 (houses 1, 6 and 7 are all 3 roads away). The sample's max/min (4 and 2) are unaffected.

## Verification

Sample 2 (8 13) gives −1 as required. For all (X, Y) with 1 ≤ X, Y ≤ 40, the output was checked by brute force: −1 exactly when Y ≤ X ≤ 2Y fails, and otherwise a simple connected graph on ≤ 1000 vertices whose eccentricities (computed by BFS from every vertex) have max X and min Y.
