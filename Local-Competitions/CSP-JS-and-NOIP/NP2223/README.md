# NP2223 — 建造軍營 (barrack)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2223). Time limit 1.000 s, memory 256 MB. File I/O: read from barrack.in, write to barrack.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

A connected undirected graph has n cities (n ≤ 5·10⁵) and m roads (m ≤ 10⁶, no multiple edges or self-loops). Choose a non-empty set S of cities for barracks and any set G of roads to guard. The enemy attacks one road; guarded roads cannot be cut. The scheme is valid if, whichever road is attacked, all barracks remain mutually reachable. Count the valid schemes modulo 1,000,000,007.

## Answer

`solution.cpp` (C++17). Only bridges matter: deleting a non-bridge road never disconnects anything, while an unguarded bridge forces S to lie entirely on one side of it. Contracting the 2-edge-connected components gives the bridge tree. If U is the set of components meeting S, every bridge of the minimal subtree τ(U) must be guarded and every other road is free, contributing a factor 2^(m − |τ(U)|). With w_i = 2^|C_i| − 1 (barracks choices inside component i) and z = 1/2, the answer is 2^m · F with F = Σ_{U≠∅} Π w_i · z^|τ(U)|.

F is evaluated by a tree DP with three states per node (sums over configurations of the subtree, weighted by Πw · z^(spanning edges inside)): A_u (the spanning tree of U contains u), B_u (it avoids u), and C_u (U measured with τ(U ∪ {u})). A non-empty part of a child subtree either stays detached — possible only when nothing outside it is chosen — or joins through the child with a factor z·(C_v − 1). Writing P = Π_v (1 + z(C_v − 1)) over the children v:

- C_u = (1 + w_u) · P
- A_u = w_u · P + (P − 1 − Σ_v z(C_v − 1))
- B_u = 1 + Σ_v (A_v + B_v − 1)

and F = A_root + B_root − 1. Bridges are found with an iterative DFS (recursion depth would overflow at n = 5·10⁵).

A caution from development: a two-state DP (only A and B) is **wrong** — when a parent connects through a child v, the child's internal spanning tree is τ(U_v ∪ {v}), not τ(U_v), so the C state is essential. The two-state version overcounts (e.g. it gives 21 instead of 18 on the 3-vertex path).

## Verification

Both samples reproduce (5 and 184). 123 random small connected graphs (n ≤ 7) against a brute force that enumerates all (S, G) pairs and checks the attack condition directly: 0 mismatches.
