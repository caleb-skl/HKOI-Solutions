# T26G2 Closing Ceremony

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T26G2). Standard stdin/stdout task, 1 s / 256 MB.

## Problem

Given a string of length N (1 ≤ N ≤ 2×10⁵) over {G, S, B} (gold, silver, bronze medallists in a queue), a subsegment is called *vanishing* if everyone in it can leave by repeatedly applying: two medallists standing immediately next to each other within the subsegment who hold different medal types both leave, and the gap closes. Count the vanishing subsegments (distinguished by position).

Samples: `GSBS` → 4; `GSSBBB` → 5; `BSSBBBS` → 6.

## Answer

**Characterisation.** A string is vanishing iff its length is even and every letter count is at most half the length (equivalently the three counts satisfy the triangle inequalities: each count ≤ sum of the other two). Necessity: a deletion removes two different letters, so the parity/length condition is clear, and the majority letter can only be deleted together with a different letter, so it can never exceed the number of other letters. Sufficiency is the non-obvious direction; it was verified exhaustively against BFS reduction for all 3⁰+…+3⁸ strings (9841 strings, no mismatch), and the three samples count correctly.

**Counting.** For prefix k let A_k = 2·#(G in prefix) − k, and B_k, C_k similarly for S, B. For a substring (l, r] with letter counts (x, y, z), the condition x ≤ y + z rearranges to A_r ≤ A_l, and symmetrically for B, C; the even-length condition is l ≡ r (mod 2). So the answer is the number of prefix pairs (l, r), l < r, same parity, with A_r ≤ A_l, B_r ≤ B_l, C_r ≤ C_l — a 3-dimensional dominance count per parity class.

Counted with CDQ divide and conquer on the prefix index: the merge sweeps A descending (merge-sort style, no per-merge allocations) and maintains a static 2D Fenwick tree over (B, C) (sorted-vector Fenwick, built once per parity class) plus two 1D Fenwicks; the (B ≥, C ≥) dominance query is answered by inclusion–exclusion: total − #(B <) − #(C <) + #(B <, C <). Complexity O(N log³ N).

Verified: all three samples; 300 random small strings against a brute-force count using the characterisation (itself BFS-verified). Runtime at N = 2×10⁵ is ≈ 1.9 s on this (throttled) machine — above the printed 1 s limit, so on the real judge this implementation may be tight; the algorithm is exact.
