# S243 — Stop the Avalanche!

Source: HKOI (Senior), Local Competitions — https://judge.hkoi.org/task/S243 (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On a triangular hillside of size N (row x has x cells), a snowball starts at (1, 1) at time 0 and rolls down — from (x, y) to (x+1, y) or (x+1, y+1) — avoiding trees. It stops when it reaches a cell whose two children are both trees; once it reaches row N it can never be stopped. The path is adversarial. At most once, adaptively, you may cast a spell that plants trees on an upward triangle of size k′ ≤ K (top (r, c)), provided the triangle does not contain the snowball's current cell. For each query K_i, find the earliest time by which the snowball can be guaranteed to be stopped in the worst case, or −1 if it cannot be guaranteed at all.

## Answer

For a fixed set of trees, the worst-case stop time from a cell is a DAG DP: V(p) = 0 if p is a trap (both children trees), ∞ if p is in row N, else 1 + max over non-tree children. Let B0 be this value with no spell. With the spell still available, define A(p) by the game recursion: A(p) = 0 if p is already a trap, ∞ if p is in row N, and otherwise the minimum of (a) casting now — min over all triangles Δ of size ≤ K with p ∉ Δ of B_Δ(p), where B_Δ is the fixed-tree DP with Δ planted — and (b) moving on, 1 + max over non-tree children of A(child). The answer for a query is A((1, 1)).

The implementation computes B0 once, then processes triangles grouped by increasing size, maintaining bestCast[p] = min over processed Δ ∌ p of B_Δ(p). Each B_Δ is evaluated only on the ancestor region of Δ (cells whose downward cone meets Δ — outside it B_Δ = B0), characterised by a per-row column interval. Queries are answered offline in increasing K with one A-DP each; K = 0 is answered directly by B0.

Verified on both samples and against an independent Python implementation of the same game recursion on 60 random small instances (N ≤ 6), including monotonicity of the answers in K. Complexity is roughly O(K · N² · avg. region size): exact and fast for K = 0 at any N ≤ 3000 and practical for general K up to about N ≈ 100, but too slow for large N with large K.
