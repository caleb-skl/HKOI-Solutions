# PC2523 Diverse 01-tree

Source: CityU-HKSC group, PC2523. (The problem statement is © Hong Kong Olympiad in Informatics Organizing Committee, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PC2523 — standard I/O. Limits: 1 s, 256 MB.

## Problem

A tree on $N \le 10^5$ vertices is coloured 0/1. It is *diverse* if no length-2 path $u\!-\!v\!-\!w$ (distinct vertices) is monochromatic — equivalently, at every vertex, at most one neighbour shares the vertex's colour. Find the minimum number of vertex recolourings that makes the tree diverse.

Sample: the 5-vertex tree with colours $1\ 1\ 0\ 1\ 1$ needs 1 flip (vertex 2).

## Answer

Root the tree and DP with states $dp[v][c][k]$: the minimum flips in $v$'s subtree when $v$ takes colour $c$ and $k \in \{0,1\}$ records whether $v$ already has a child of colour $c$. A child with colour $c$ consumes $v$'s one same-colour slot, and symmetrically $v$ consumes the child's slot, so such a child must be in its own $k = 0$ state; a child of the other colour may be in either state. Children are merged with a two-state knapsack over the slot. The answer is the minimum over $c, k$ at the root.

Verification: the sample reproduces; 40 random small trees match enumeration of all $2^N$ colourings checked literally against the definition.
