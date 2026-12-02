# PL21A — Allowance Exhaustion

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL21A). Time limit 3.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

An undirected simple graph has N ≤ 1000 nodes and M ≤ 10⁴ edges with weights 0 ≤ w ≤ 10⁹. Find the maximum total weight of a walk of exactly T edges (T ≤ 10⁹) from node 1 back to node 1, vertices and edges reusable, weights counted per traversal. Output −1 if no such walk exists.

## Answer

`solution.cpp` (C++17). Direct DP over walk lengths up to B = 4N + 5 handles small T. For larger T it uses max-plus eventual periodicity: let λ = p/q be the maximum cycle mean of node 1's component (Karp's algorithm with exact fractions). Then g(T + d) = g(T) + λ·d for all sufficiently large T, where d is the cyclicity of the critical graph — computed as follows: with scaled weights w′ = q·w − p (maximum cycle mean 0), take the longest-path potentials by Bellman-Ford; the tight arcs (pot[v] = pot[u] + w′) inside their SCCs of size ≥ 2 are exactly the arcs on maximum-mean cycles; d is the gcd of those SCCs' periods (each from BFS levels and the gcd of level[u] + 1 − level[v] over its arcs). λ·d is an integer because q divides every critical cycle length. The answer for T > B is extrapolated from the largest computed length T₀ ≤ B with T₀ ≡ T (mod d); if that class is infeasible the answer is −1.

## Verification

All three samples reproduce (36, 38, −1). Against full DP up to T = 300 on 100 random small graphs (N ≤ 9, varied weight styles including large weights up to 10⁶ and zero-heavy graphs) — 8,300 (graph, T) checks covering the extrapolation regime heavily, 0 mismatches. A T = 10⁹ query on an N = 200 graph answers in well under a second.
