# NP2422 — 遺失的賦值 (assign)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2422). Time limit 1.000 s, memory 512 MB. File I/O: read from assign.in, write to assign.out. (The problem statement is © China Computer Federation.)

## Problem

Variables x_1..x_n (n ≤ 10⁹) take values in [1, v] (v ≤ 10⁹). There are forgotten implications "if x_i = a_i then x_{i+1} = b_i" for i = 1..n−1, and m ≤ 10⁵ known unary constraints x_{c_j} = d_j. Count, modulo 1,000,000,007, the choices of all (a_i, b_i) for which at least one assignment satisfies everything.

Sample (three cases): (n, m, v) = (2, 1, 2) with x_1 = 1 → 4; (2, 2, 2) with x_1 = 1, x_2 = 2 → 3; (2, 2, 2) with x_1 = 1, x_1 = 2 → 0.

## Answer

`solution.cpp` (C++17). Contradictory unary constraints give 0. Otherwise the constrained positions split the chain into independent segments. On any segment with at most one end fixed, every (a, b) admits an assignment (build x greedily outward from the fixed end; backwards construction uses v ≥ 2 to dodge a_i). On a gap of L edges with both ends fixed (α on the left, β on the right), the reachable set from α is a singleton {cur} until the first edge with cur ≠ a_i, after which it is everything; hence (a, b) fails iff the forced chain a_1 = α, a_i = b_{i−1} runs through all L edges and ends with b_L ≠ β — exactly (v−1)·v^{L−1} bad choices out of v^{2L}. The answer is

∏_gaps (v^{2L} − (v−1)v^{L−1}) · v^{2·(edges outside gaps)} mod 1e9+7,

with fast modular exponentiation per gap (at most m gaps, L up to 10⁹).

## Verification

All three sample cases reproduce (4, 3, 0). 120 random small instances (n ≤ 4, v ≤ 3, including contradictory and empty unary sets) against brute-force enumeration of all (a, b) and all x assignments: 0 mismatches.
