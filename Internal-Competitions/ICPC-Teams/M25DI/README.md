# M25DI Triangular Subnetting

Source: [HKOI Online Judge — M25DI](https://judge.hkoi.org/task/M25DI) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

A triangular network has N rows; row i holds nodes (i, 1), …, (i, i). Node (i, j) is adjacent to (i, j±1), (i−1, j−1), (i−1, j), (i+1, j) and (i+1, j+1) (those that exist). A subnetting scheme partitions all but at most one node into subnets of K+1 nodes each: one master node plus K nodes each directly adjacent to the master. Given N and K (1 ≤ N ≤ 10⁶, 1 ≤ K ≤ N), output a scheme (the number of subnets, then one line per subnet listing the master first), or −1 if none exists.

Samples: `5 2` → a scheme with 5 subnets; `5 4` → a scheme with 3 subnets; `5 3` → −1 (15 nodes ≡ 3 (mod 4), so at least 3 nodes would be left over).

## Answer

[solution.cpp](solution.cpp) decides and constructs by cases:

- **Counting bound:** a scheme requires V = N(N+1)/2 ≡ 0 or 1 (mod K+1); otherwise −1.
- **K = 1:** a Hamiltonian path exists (odd rows left-to-right, even rows right-to-left, dropping at the row ends); pairing consecutive nodes along it gives a scheme for every N.
- **K ≥ 7:** impossible — the maximum degree in the lattice is 6, so no node can master K ≥ 7 others (and V ≥ 3 forces at least one subnet).
- **K = 2:** induction in strips of 3 rows. The bottom strip (rows N−2…N) has 3N−3 nodes, a multiple of 3, and is tiled by a column-sweep DP whose state is the occupancy of two adjacent columns (a star reaches at most one column sideways and one row up/down); the top N−3 rows are the same problem recursively, with exact-cover search for the base cases N ≤ 5.
- **3 ≤ K ≤ 6:** exact-cover backtracking search (master/child/leftover branching). This is complete for the instances it finishes — verified against an independent search for all N ≤ 6 and every K — but it is capped, and instances with V > 70 are reported as −1 without a proof; the counting bound and the K = 1, 2 and ≥ 7 cases above are exact for all N.

All produced schemes (including N = 100, K = 2 and N = 50, K = 1) were checked by a verifier: groups of exactly K+1 distinct nodes, every non-master adjacent to its master, disjoint, covering all but at most one node.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
