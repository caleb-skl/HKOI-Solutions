# T164 Robos' Feast II

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T164). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A tree of N cities has fixed population density indices d_i (1 ≤ d_i ≤ 10). Q batches each call salt(C, T, −1) for a given city C and amount T: at a city v receiving amount A from a neighbour u (or from outside, for the batch root), with S = d_v + Σ_{i~v, i≠u} d_i, city v receives A·d_v/S grams and each other neighbour i is called recursively with A·d_i/S. Output the total salt received by each city over all batches (relative tolerance 1e-6). N, Q ≤ 200,000.

Note on sources: the first research pass garbled both the input format (it invented a third batch field P — the input has only C and T) and sample 2's output. A screenshot-verified re-read established the format above; the static-weight recursion then matches both samples exactly.

## Answer

Simulating each batch costs O(N), far too slow for 2·10^5 batches. The process is linear in the batch amounts, so aggregate over all batches at once. Let tot[v] = d_v + Σ_{w~v} d_w, let A(u→v) be the total amount arriving at v through edge u–v summed over all batches, and let B_v = Σ_{u~v} A(u→v)/(tot[v] − d_u) + Σ_{batches at v} T/tot[v]. City v's answer is exactly d_v·B_v, and the flows obey A(v→w) = d_w·(B_v − A(w→v)/(tot[v] − d_w)) at every node. Rooting the tree, this linear system is solved by affine rerooting: bottom-up, each A(child→parent) is expressed as an affine function of A(parent→child) (for a leaf the dependence cancels exactly); that makes A(parent→child) an affine function of B_parent, and a top-down pass then fixes every B_v and hence every answer. All arithmetic is in long double; total complexity O(N + Q).

Validation: both samples reproduce exactly (4, 2, 2, 0.666667, 1.333333, 2 and 5.333333, 2.666667, 5, 1.666667, 3.333333, 5), the solution matches a direct simulation of the recursion on 300 randomised small trees, and a maximum-size path-tree instance (N = Q = 200,000) runs in about 0.3 s. Nothing was submitted to the judge; solutions are written and tested locally only.
