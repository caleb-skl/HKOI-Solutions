# NP1821 旅行 (Travel)

Source: CSP-JS-and-NOIP group, NP1821. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1821 — file I/O: `travel.in` / `travel.out`. Limits: 1 s, 512 MB.

## Problem

A connected undirected simple graph has $n$ cities and $m \le n$ roads (a tree, or exactly one cycle); $n \le 5000$. Xiao Y picks a starting city, then repeatedly moves to an unvisited neighbouring city or backtracks along the road by which she first reached the current city. She records the cities in first-visit order. Output the lexicographically smallest possible first-visit sequence.

Samples: the tree with edges 1-3, 2-3, 2-5, 3-4, 4-6 → `1 3 2 5 4 6`; adding edge 4-5 (one cycle) → `1 3 2 4 5 6`.

## Answer

The first-visit edges form a spanning tree $T$ (the graph itself for a tree; the graph minus one cycle edge in the unicyclic case), and the walk is a depth-first traversal of $T$: backtracking past a city whose $T$-subtree is still unvisited would strand it, because a visited city can only be re-entered by backtracking from its own child. (Sample 2 shows the one exception that proves the rule: backtracking at 2 before visiting 5 is fine because 5 is still reachable through the cycle edge 4-5 — i.e. the omitted cycle edge is 2-5.)

For a fixed tree, the lexicographically smallest DFS preorder starts at city 1 and always descends to the smallest unvisited neighbour: after any common prefix, every DFS continuation must next visit an unvisited neighbour of the deepest open ancestor, so the greedy choice is smallest at every step. For the unicyclic case, minimise over all cycle edges whose removal gives $T$ (found by leaf-stripping). $O(n^2 \log n)$ worst case.

Verification: both samples reproduce exactly; 300 random small trees and unicyclic graphs ($n \le 8$) agreed with an exhaustive enumeration of all legal walks.
