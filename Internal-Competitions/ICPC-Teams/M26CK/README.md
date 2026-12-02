# M26CK Kounterstrategy

Source: [HKOI Online Judge — M26CK](https://judge.hkoi.org/task/M26CK) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Alice and Bob build a string S (initially empty) over {a, b}, Alice first, alternating, for exactly K moves (1 ≤ K ≤ 10⁹; T up to 10⁵ cases). Alice wins if the final string contains more occurrences of "ab" than of "ba" as substrings, Bob if the reverse, else a draw; both play optimally. Output `Alice`, `Bob` or `Draw` per case.

**Two statement variants rotate on the judge.** Variant A (seen on the first six loads of the first research session) allows three moves: append a, append b, or replace S by SS. Variant B (seen from load 7 of that session onward, and on all 12 loads of a second session — it is the live-last variant, and the one archived here) adds a fourth move: reverse S. Samples are identical in both: K = 1..5 → Draw, Draw, Alice, Draw, Alice.

## Answer

[solution.cpp](solution.cpp). The outcome is the same under both variants: **Draw for K = 1 and for all even K; Alice for all odd K ≥ 3; Bob never wins.**

Why: write a = 0, b = 1. Each adjacent pair contributes (next − current) to f_ab − f_ba, so the sum telescopes: f_ab(S) − f_ba(S) = (last char) − (first char) ∈ {−1, 0, 1}. Only the first and last characters matter. Doubling SS never changes them; appending sets the last character; reversing swaps them.

- Variant A: the first character is fixed forever by the first append. Alice opens by appending a; Bob can then never reach (b, a). If K is odd ≥ 3, Alice appends b on the last move and finishes at (a, b) — a win. If K is even, Bob appends a on the last move and forces (a, a) — a draw. K = 1 leaves a one-character string — a draw.
- Variant B: the game has five states (empty, aa, ab, ba, bb). Backward induction on (state, moves remaining, player to move) settles into a period-2 table from r = 2 onward (with an odd number of moves remaining and Alice to move: every nonempty state except bb is a win for the player who will move last in the right role, etc.); evaluating the table at (empty, K, Alice) gives exactly the pattern above. The induction was additionally confirmed by exhaustive game-tree search over the exact (first, last, score) state space for all K up to 24, for both variants.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
