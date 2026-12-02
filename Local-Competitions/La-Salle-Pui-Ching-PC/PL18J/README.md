# PL18J — Jakanda Forever

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL18J). Time limit 2.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

A tree of N ≤ 5×10⁵ cities has roads with lengths. Two walkers start at cities u and v and walk toward each other at 1 mile per day, resting at night; the scout spots the rebels iff they are at the same location at night. Q ≤ 5×10⁵ events: type 1 u v asks whether they meet at night (output "JAKANDA FOREVER" if yes, "WE NEED BLACK PANDA" if no); type 2 i l changes the length of road i to l.

## Answer

`solution.cpp` (C++17). The walkers are at the same point at night iff the path distance dist(u, v) is even (after D/2 nights both stand at the midpoint; for odd D they cross during a day). Only parities matter: dist(u, v) ≡ pd[u] + pd[v] (mod 2), where pd[x] is the parity of the root-to-x distance, because the −2·dist(root, lca) term is even. Changing a road's length parity flips pd on the whole subtree below that road, so an Euler tour flattens subtrees to intervals and a Fenwick tree maintains range-xor flips with point queries: pd[x] = pd₀[x] ⊕ flips(tin[x]). O((N + Q) log N), with an iterative DFS for the tour.

## Verification

Sample reproduces (odd, odd, even after the road change, odd). 200 random small trees with mixed query/update events against a naive per-query path-sum brute force: 0 mismatches.
