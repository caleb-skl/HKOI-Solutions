# M1942 Connectedness Calculation

Source: [HKOI Online Judge — M1942](https://judge.hkoi.org/task/M1942) · Standard I/O task (floating-point answer, tolerance 10^-6). Time limit 1.000 s, memory 256 MB. Only one variant of the task page was observed across repeated loads in the research session; no second variant is known.

## Problem

Start with the complete graph on N nodes. Remove each edge independently with probability p/100 (so each edge survives with probability q = 1 − p/100). Compute the expected number of connected components of the resulting graph.

Input: T (number of queries), then T lines each with N_i and p_i. Output T lines with the expected number of components for each query, within absolute or relative error 10^-6.

Constraints: 1 ≤ T ≤ 101 queries; 1 ≤ N ≤ 50; 0 ≤ p ≤ 100 (integer).

## Sample

Input:
```
4
2 60
3 50
50 100
50 0
```
Output:
```
1.6000000000
1.6250000000
50.0000000000
1.0000000000
```

## Answer

[solution.cpp](solution.cpp) — Count components by their vertex sets. A fixed set S of k vertices forms exactly one component iff the induced subgraph on S is connected and none of the k(N − k) edges between S and its complement survives. Writing a_k = P(G(k, q) is connected), linearity of expectation over all vertex subsets gives

E(N, q) = Σ_{k=1}^{N} C(N, k) · a_k · (1 − q)^{k(N−k)}.

The a_k come from the classical recurrence for the component containing a fixed vertex: G(k, q) is disconnected iff that component has some size j < k, is internally connected, and has no edges to the remaining k − j vertices, so

a_1 = 1,  a_k = 1 − Σ_{j=1}^{k−1} C(k−1, j−1) · a_j · (1 − q)^{j(k−j)}.

Queries are grouped by p; for each distinct q the table a_1..a_50 costs O(50^3), and each query is then an O(N) sum. All arithmetic is long double, with (1 − q)^0 taken as 1. The degenerate cases fall out of the formula: q = 0 forces a_k = 0 for k ≥ 2 and E = N; q = 1 gives a_k = 1 with only the k = N term surviving, E = 1; N = 1 gives 1 for every p.

Testing: the sample matches exactly. An independent brute force enumerating all edge subsets with their exact probabilities agrees to within 5×10^-11 on 44 cases (every N ≤ 6 against p ∈ {0, 10, 25, 50, 75, 90, 100}, plus N = 7 at p ∈ {25, 50}). Monte Carlo simulation agrees within sampling error on larger cases, including near the connectivity threshold (N = 50, p = 95: simulated 5.625 ± 0.038 vs computed 5.657; N = 50, p = 90: z = 2.2; N = 30, p = 90: z = 1.5). Edge cases N = 1 (all p), p = 0 (answer 1) and p = 100 (answer N) verified for several N up to 50.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
