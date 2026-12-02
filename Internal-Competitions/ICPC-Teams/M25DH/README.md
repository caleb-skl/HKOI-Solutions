# M25DH Breaking Nine Tiles

Source: [HKOI Online Judge — M25DH](https://judge.hkoi.org/task/M25DH) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Nine tiles stand in a circle, numbered 1–9 clockwise; tile i carries a value A_i. The player starts on tile 1 with a counter X. Breaking the tile underfoot adds the current X to the total time and then replaces X by X ⊕ A_i. Moving to an adjacent tile costs T. The player may pass through **broken** tiles — stepping onto an unbroken tile breaks it on the spot — and must break all nine tiles with minimum total time. (1 ≤ T ≤ 10⁹, 0 ≤ X, A_i ≤ 10⁹.)

Samples: T=10, X=5, A = 3 7 2 6 4 8 1 5 9 → 131; T=1, X=1, all A_i = 1 → 13.

> The movement rule is the crux: if passing through unbroken tiles were allowed, sample 1 would admit 129 (break 1–7, walk through tile 8, break 9, come back for 8: break costs 39 + 9 moves × 10). The printed answer 131 is exactly the optimum under the broken-tiles-only reading (the plain clockwise sweep: break costs 51 + 8 × 10), so that is the rule implemented here.

## Answer

[solution.cpp](solution.cpp). Since unbroken tiles cannot be crossed, the broken set is always an arc containing tile 1 and the player stands at one of its ends; the running X is X0 ⊕ (xor of the arc), a function of the arc alone. DP over arcs (left end, length, side stood on): expanding the arc by one tile costs the break price X0 ⊕ xor(arc) plus T × the distance travelled through the arc to reach the new tile — 1 step from the near end, `length` steps from the far end. Verified on both samples and against a Dijkstra search over the raw action space (move through broken tiles / step-and-break) on 60 random instances.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
