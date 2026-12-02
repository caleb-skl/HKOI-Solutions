# NP2523 — 樹的價值 (tree)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2523). Time limit 2.000 s, memory 512 MB. File I/O: read from tree.in, write to tree.out. (The problem statement is © China Computer Federation.)

## Problem

A rooted tree (root 1, parents given) has height at most m. Assign a non-negative integer a_i to every node; let S_i be the set of values in node i's subtree. Maximise Σ_i mex(S_i) over all assignments. t ≤ 5 test cases; n ≤ 8,000; m ≤ min(n−1, 800).

Samples: (n=5, parents 1 1 2 2) → 9, attained by a = (3,2,0,0,1); (n=7, parents 1 1 2 2 2 3) → 13, attained by a = (4,3,1,2,0,1,0).

## Answer

`solution.cpp` (C++17). Reformulate with κ_i = mex(S_i). A κ vector is attainable iff (1) κ is monotone (κ_parent ≥ κ_child, since mex is monotone under supersets) and (2) need(i) ≤ |subtree_i| for all i, where need(leaf) = κ_leaf and need(i) = Σ_c need(c) + (κ_i − max_c κ_c) — the number of distinct values forced into subtree i. Bottom-up, for each node and each κ compute V(κ) = max of (subtree sum − need) and H(κ) = max need among V-optimal assignments; the answer is max_κ V_root(κ) + H_root(κ). The merge over children uses states (M, T) = (max child κ, Σ child κ − M) holding lexicographic (ΣV_c, T + Σ(H_c(κ_c) − κ_c)); slice M only needs T ≤ Σ_c min(sz_c, M) − M. V_c is concave in κ (verified empirically on thousands of random trees and re-checked at runtime, with a naive-convolution fallback), so the κ_c ≤ M part is a divide-&-conquer sup-convolution — the argmax interval of the V-part then bounds the scan for the H-part — and the κ_c > M part uses prefix maxima over the active diagonals D = T + M. Children are merged in increasing size order. Evaluation per κ splits at κ = s − Tmax(M): beyond it a direct scan over T, within it the candidate per M is constant and is swept with a heap.

Two implementation traps worth recording: in the D&C sup-convolution, an infeasible midpoint (no valid k) must not narrow the search range of either side; and lexicographic (sumV, sumE) D&C is unsafe — the convolution is run on V alone and the E-part is recovered by scanning the V-argmax interval.

## Verification

Samples give 9 and 13. A Python reference DP (naive (M, S) merge) was verified against brute force on 120 random trees (n ≤ 7) and the closed forms for stars (n+1) and chains (n(n+1)/2); this implementation matches the Python DP on 358 random trees (two seeds, n ≤ 40). Closed forms also confirmed at n = 8000 (chain 32,004,000; star 8,001). Performance on a throttled shared VM: perfect 3-ary tree n = 3,280 ≈ 0.7 s; balanced binary, random recursive and thick-chain (height 800) trees at n = 8,000 ≈ 1.5–3 s; a pure chain of 8,000 (height 7,999, outside the m ≤ 800 bound) ≈ 7 s.
