# NP1923 — 樹的重心 (Tree Centroid)

Source: CSP-J/S & NOIP (Local Competitions), via the HKOI Online Judge (https://judge.hkoi.org/task/NP1923). Time limit 3.000 s, memory limit 256 MB. (The problem statement is © HKOI.)

## Problem

A *centroid* of a tree is a node whose removal leaves every component with at most half the tree's nodes (a tree has one or two centroids). For every edge of the given tree, cut the edge; the edge's *weight* is the sum of the labels of the centroids of the two resulting trees. Output the sum of the weights over all edges, for each of `T ≤ 5` test cases. The sum of `n` over all cases is at most `3×10⁵`, and the sum of all answers is at most `10¹⁸`. Input is read from `centroid.in`, output written to `centroid.out`. (Three further samples are offered on the judge only as downloadable files `centroid2..4.in/.ans`.)

### Sample

Input:

```
2
5
1 2
2 3
2 4
3 5
7
1 2
1 3
1 4
3 5
3 6
6 7
```

Output: `32` and `56`. For the first tree the four edge weights are `1+2+3 = 6`, `2+3+5 = 10`, `2+3+4 = 9`, `2+5 = 7` (the statement lists the centroid sets per edge).

## Answer

`solution.cpp` (C++17, file I/O via `freopen` on `centroid.in` / `centroid.out`). Root the tree at 1. The edge to child `c` splits the tree into `subtree(c)` and its complement, so the task is to find the centroid(s) of every rooted subtree and of every subtree complement.

A centroid is found by walking towards the unique part larger than half the component, if any. For a subtree, the walk follows heavy-child pointers; part sizes decrease along a heavy path, so binary lifting on heavy jumps reaches the centroid in `O(log n)`. For the complement of `subtree(c)` (size `total = n − subSize[c]`), start at `parent[c]`: first lift up the ancestor chain to the first node whose "up part" `n − subSize` is at most `total/2` (the predicate is monotone along the chain, so binary lifting applies); then either stop there, veer into a heavy side subtree (the heavy-path walk again, with the complement's total), or — if the part towards `c` is the heavy one — descend the ancestor path towards `c`, again by a monotone binary lift, possibly veering into a side subtree at the stopping node. In every case a second centroid exists iff some part at the centroid equals exactly `total/2`, and the neighbouring node across that part is the second centroid. Each edge costs `O(log n)`.

## Verification

The sample reproduces (32; 56). Checked against a from-the-definition brute force (for every edge, test every node of both sides against the ≤ half rule) on 148 trees — random trees, paths and stars with `n ≤ 14` — 0 mismatches. A path and a random tree with `n = 3×10⁵` each run in about 0.6 s on the archive machine.
