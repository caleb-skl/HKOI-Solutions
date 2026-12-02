# PC2525 Max XOR on Tree

Source: CityU-HKSC group, PC2525. (The problem statement is © Hong Kong Olympiad in Informatics Organizing Committee, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PC2525 — standard I/O. Limits: 2 s, 512 MB.

## Problem

A tree on $N \le 2 \times 10^5$ nodes has weights $W_i < 2^{30}$. Answer $Q \le 2 \times 10^5$ queries $(S, T, X)$: the maximum of $W_j \oplus X$ over all nodes $j$ on the path from $S$ to $T$.

Sample: answers 6, 11, 0.

## Answer

Root the tree and build a persistent binary trie (bits 29 down to 0) along root paths: $\text{version}[v] = \text{version}[\text{parent}]$ with $W_v$ inserted, every trie node storing a count. For a query with $l = \mathrm{lca}(S, T)$, the path's weights are the multiset $\text{version}[S] + \text{version}[T] - \text{version}[l] - \text{version}[\text{parent}(l)]$; walking the trie with these four counts, at each bit take the child that makes the XOR bit 1 whenever its combined count is positive. LCA is by binary lifting.

Verification: the sample reproduces; 40 random small trees with random queries match explicit path enumeration.
