# S263 — Set

Source: HKOI (Senior), Local Competitions — https://judge.hkoi.org/task/S263 (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Each card is a string of length L over {A, B, C}. A *set* is three cards that, in every feature, are all the same or all different. A *complete deck* contains each of the 3^L cards exactly once. Given N cards (N a multiple of 3, duplicates allowed), add M complete decks (M of your choice) and partition all N + M·3^L cards into valid sets. Output M, the number K of sets, and the sets. K must not exceed 2×10^5. The game is guaranteed to be winnable.

Writing A = 0, B = 1, C = 2, a triple is a set iff its vectors sum to (0, …, 0) mod 3 in (Z_3)^L. A deck's coordinate sum is 3^L ≡ 0 (mod 3) per coordinate... more precisely each coordinate of the deck sum is 3^{L−1}·(0+1+2) = 3^L ≡ 0 (mod 3), so decks never change the total sum: a necessary condition for winnability is that the input's own coordinate sum is ≡ 0 (mod 3) in every coordinate.

## Answer

Approach used by `solution.cpp`:

1. Remove constant triples (v, v, v) from the input counts, leaving a reduced count vector c′ with entries in {0, 1, 2} (still summing to ≡ 0 mod 3 per coordinate, total ≡ 0 mod 3).
2. Add M = 1 deck. The remaining task is an exact cover of the count vector c′ + 1 by zero-sum triples, found by backtracking search: always branch on a scarcest point (preferring points that still hold input cards), try partners in scarcest-first order with randomised tie-breaks, and try the constant triple (v, v, v) last. If the search exhausts its node budget it restarts with a different shuffle; M = 2 and M = 3 are fallbacks.

Why one deck should always be enough (conjecture, with evidence): with no deck at all the statement is false — e.g. at L = 2 the multiset {00×2, 11×2, 01, 10} sums to zero but contains no valid set at all (its support lies in the cap {0,1}²). Adding one full deck breaks every such obstruction in all experiments run:

- ILP over line-type variables (minimising decks): hundreds of random reduced instances at L = 2, 3, 5 — every one partitioned with at most 1 deck; the large majority needed 0.
- This search solves all 729 reduced count vectors at L = 2 exhaustively, and hundreds of random instances at L = 3 and L = 4 (node counts stay in the hundreds of thousands at most).

Known limitation: the backtracking search is exponential in the worst case, and on dense random reduced instances at L ≥ 5 it can exceed its node budget (the instances are still partitionable with one deck, per ILP). The three samples are reproduced (for sample 2 the solution uses M = 1, which the statement explicitly allows — cf. sample 3), and the solver was verified end-to-end (valid sets, exact multiset) on random winnable instances for L ≤ 4.
