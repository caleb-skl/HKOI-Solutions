# M2544 Strided Clique MSF

Source: [HKOI Online Judge — M2544](https://judge.hkoi.org/task/M2544) · Time limit: 1.500 s · Memory limit: 512 MB · File I/O: msf.in / msf.out

## Problem

A graph on vertices 1..N starts with no edges. Operation i gives L_i, R_i, K_i, W_i and adds an edge of weight W_i between every pair of vertices in the arithmetic progression {L_i, L_i + K_i, …, R_i} (it is guaranteed that R_i − L_i is a positive multiple of K_i). After all M operations, find the total weight of the Minimum Spanning Forest of the resulting graph.

(The page's first loads showed a 1.000 s / 256 MB variant with vertices numbered 0..N−1; the sample is the same under either numbering.)

## Input

First line: N M. Then M lines, each with L_i R_i K_i W_i.

## Output

One integer: the MSF total weight.

## Samples

Input:
```
8 3
1 4 1 3
2 6 2 2
5 7 2 4
```
Output:
```
14
```
(The cliques are {1,2,3,4} at weight 3, {2,4,6} at weight 2 and {5,7} at weight 4; an MSF uses edges of weights 3 + 3 + 2 + 2 + 4.)

## Constraints

1 ≤ N ≤ 10^5; 1 ≤ M ≤ 5×10^5; 1 ≤ L_i < R_i ≤ N; 1 ≤ K_i < N; R_i − L_i a positive multiple of K_i; 1 ≤ W_i ≤ 10^9. Subtask groups: case 1: N, M, K_i ≤ 5; case 2: ≤ 100; cases 3–4: ≤ 2000; cases 5–7: N ≤ 10^5, M ≤ 10; cases 8–9: M ≤ 5×10^4, K_i = 1; case 10: M ≤ 5×10^4, K_i ≤ 2; case 11: M ≤ 10^5, K_i ≤ 2; cases 12–13: M ≤ 5×10^4, K_i ≤ 10; case 14: M ≤ 10^5, K_i ≤ 10; cases 15–20: N ≤ 10^5 with M up to 10^5, 2×10^5 and 5×10^5.

## Answer

[solution.cpp](solution.cpp) — Kruskal over the operations in increasing W: within one operation, linking consecutive progression elements is enough (any other clique pair is then connected through links of weight at most W). For small strides (K ≤ 300) a per-(K, residue) "next unlinked position" DSU skips links already established by cheaper operations, so each link is processed once per chain; for large strides the progression has at most N/K elements and is scanned directly. (The program reads msf.in/msf.out, falling back to stdin/stdout.) Verified on the sample and against explicit-clique Kruskal on random small cases.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
