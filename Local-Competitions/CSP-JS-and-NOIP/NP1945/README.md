# NP1945 多叉堆 (Multi-way Heap)

Source: CSP-JS-and-NOIP group, NP1945. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1945 — file I/O: `heap.in` / `heap.out`. Limits: 1 s, 256 MB. The page notes unofficial test data.

## Problem

$n$ nodes start as singleton trees. Operations ($n, q \le 3\times10^5$), online — the arguments are decoded as $x = (x' + ans) \bmod n$ where $ans$ is the previous type-2 answer:

1. `1 x y`: attach the root of $x$'s tree directly under the root of $y$'s tree (the two trees are guaranteed different).
2. `2 x`: for $x$'s tree of size $s$, count the labellings with values $0..s-1$ that form a min-heap (every non-root node's value ≥ its parent's), modulo $10^9 + 7$.

Sample: outputs 2, then 8. (The printed explanation enumerates only 7 of the 8 labellings for the second query; the count 8 is correct.)

## Answer

The number of heap labellings of a tree is $s! / \prod_v sz_v$, where $sz_v$ is the subtree size of $v$ (the root must take the smallest value, and the remaining values are distributed among the child subtrees multinomially). So each tree only needs its size $S$ and the product $P$ of its subtree sizes. When $x$'s tree is attached under $y$'s root, every subtree size is unchanged except $y$'s root, which grows from $S_y$ to $S_x + S_y$; hence $P \gets P_x P_y \cdot S_y^{-1} \cdot (S_x + S_y)$, maintained modulo $10^9 + 7$ with precomputed factorials and integer inverses, and a disjoint-set union to find each node's tree. A type-2 query answers $\text{fact}[S] \cdot P^{-1} \bmod (10^9+7)$.

Verification: the formula was checked against brute-force permutation counts on random small trees; the C++ was checked against an explicit-tree simulation on 120 random encoded operation sequences, 0 mismatches; the sample reproduces.
