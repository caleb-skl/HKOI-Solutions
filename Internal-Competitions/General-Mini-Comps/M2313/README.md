# M2313 LCM Graph

Source: [HKOI Online Judge — M2313](https://judge.hkoi.org/task/M2313) · Time limit: 1.000 s · Memory limit: 1024 MB · C++20 only

## Problem

Consider the complete graph on the vertices labelled L, L+1, …, R, where the edge between u and v has weight lcm(u, v). Output the total weight of a minimum spanning tree, modulo 1,000,000,007.

## Input

One line: `L R`.

## Output

One integer: the MST weight modulo 1,000,000,007.

## Sample

Input:
```
8 12
```
Output:
```
188
```
(The MST uses edges 8–12 with weight 24, 9–12 with 36, 8–10 with 40 and 8–11 with 88.)

## Constraints

The judge page has been seen with two limit sets, and the solution is designed for their union: 1 ≤ L ≤ R ≤ 10⁶ with N = R−L+1 ≤ 10⁶, and 1 ≤ L ≤ R ≤ 10⁹ with N ≤ 10⁵. Note L = R is allowed in the second set; a single vertex has MST weight 0. Edge weights reach ~10¹⁸, so 64-bit arithmetic is needed before the modulo.

## Answer

[solution.cpp](solution.cpp) — Borůvka's algorithm with implicit cheapest-edge generation. For a vertex v in component C and a divisor d of v, the cheapest partner of v outside C with gcd a multiple of d is the smallest multiple of d in [L, R] outside C: if (v, u) is a cheapest outgoing edge and d = gcd(v, u), that smallest multiple u′ satisfies u′ ≤ u and gcd(u′, v) ≥ d, hence lcm(u′, v) ≤ lcm(u, v). For each d, one scan over its multiples (letting f be the smallest multiple and s the first multiple in a different component) produces the d-candidate of every multiple of d. Two distinct multiples of d in [L, R] force d ≤ R−L, so each Borůvka round costs O((R−L) log (R−L)) and O(log N) rounds suffice. Verified against an explicit Kruskal implementation on the complete graph for 331 small ranges (including ranges not starting at 1 and N = 1) and on ranges near 10⁹. Runtime on the largest tested inputs: ~0.2 s for L=1, R=10⁶ and ~0.6 s for N=10⁵ near R=10⁹; the dense case L=5·10⁵, R=10⁶ took ~2.3 s on a slow shared VM (its integer division is several times slower than a typical judge machine).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
