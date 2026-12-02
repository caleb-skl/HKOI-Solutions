# M2603 Revolving Hearts

Source: [HKOI Online Judge — M2603](https://judge.hkoi.org/task/M2603) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

N hearts on a circular track of M cells (1 ≤ N ≤ M ≤ 2×10⁵). Heart i starts at Xᵢ (strictly increasing) and for Dᵢ seconds attempts to move one cell clockwise per second, simultaneously with the others; then it stops forever. A heart whose target cell is occupied at the start of the second stays — unless the occupant is itself moving away that second. Output every heart's position after T seconds (1 ≤ T ≤ 10⁹, Dᵢ ≤ M).

Samples include a full ring (N = M = 4) rotating by one cell, and a 7-heart case on 15 cells.

## Answer

[solution.cpp](solution.cpp). Unroll the ring: the dynamics are posᵢ(t+1) = min(posᵢ(t) + activeᵢ, posᵢ₊₁(t+1) − 1), with the closed form posᵢ(T) = min₀≤k<N ( Xᵢ₊ₖ + min(T, Dᵢ₊ₖ) − k ). Setting Zⱼ = Xⱼ + min(T, Dⱼ) − j on the doubled array turns this into a sliding-window minimum, computed with a deque in O(N). (In a full ring the formula reproduces the rotation: a full ring of active hearts rotates; one stopped heart blocks the whole ring.) Verified against a second-by-second simulation implementing the chain/vacating rule on 200 random instances; all four samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
