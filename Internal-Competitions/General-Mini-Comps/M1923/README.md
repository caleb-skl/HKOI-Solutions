# M1923 Hypercube Network

Source: [HKOI Online Judge — M1923](https://judge.hkoi.org/task/M1923) · Standard I/O task. Time limit 1.000 s, memory 256 MB.

## Problem

Consider the N-dimensional hypercube graph: the vertices are the 2^N binary strings of length N, and for a given array w[1..N] of positive integers there is an edge of weight w[p] between two strings if and only if they differ only in position p. Choose a set of edges connecting all 2^N vertices with minimum possible total weight, and output that minimum total weight modulo 1,000,000,007. (The minimum is taken over the true total first; only the result is reduced modulo 1e9+7.)

Constraints: 1 ≤ N ≤ 1000; 1 ≤ w[i] ≤ 10^5.

## Sample

Input:
```
2
3 4
```
Output:
```
10
```
(The four edges are (00,10) and (01,11) of weight 3, and (00,01) and (10,11) of weight 4; take both weight-3 edges and one weight-4 edge: 3 + 3 + 4 = 10.)

Second sample: input `3` / `9 1 7` → output `27`.

## Answer

[solution.cpp](solution.cpp) — Sort the weights increasingly: w_(1) ≤ w_(2) ≤ … ≤ w_(N). Then

MST = Σ_{k=0}^{N−1} w_(k+1) · 2^{N−1−k},

computed modulo 1e9+7 with running powers of 2 (the true value is astronomically large and never materialised).

Why this is the MST: run Kruskal's algorithm grouped by dimension. After the k cheapest dimensions have been processed, the connected components are exactly the 2^{N−k} subcubes spanned by those dimensions. The edges of the next-cheapest dimension flip one further bit, so each component is joined by such an edge to exactly one other component — the edges form a perfect matching between the components. A matching contains no cycle, so Kruskal accepts all 2^{N−k−1} of them, and the components become the subcubes of the first k+1 dimensions. Starting from k = 0 (singletons) and inducting to k = N−1 gives the formula: dimension w_(k+1) contributes 2^{N−1−k} edges. Sanity check on the second sample: sorted weights (1, 7, 9) give 1·4 + 7·2 + 9·1 = 27.

Testing: the closed form was compared against an independent brute-force MST (explicit hypercube graph with up to 1024 vertices, Kruskal with exact integer arithmetic) on 1,660 cases — exhaustive for N ≤ 3 over weights {1,2,3} and for N = 4 over {1,2}, dense random N = 4…7 with small weights, structured cases (sorted, reverse-sorted, all-equal, one large weight) up to N = 10, and random N = 5…10 with weights up to 10^5 — with zero mismatches; the compiled program's modular output agreed in every case, both samples reproduce exactly, and N = 1000 runs in a few milliseconds.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
