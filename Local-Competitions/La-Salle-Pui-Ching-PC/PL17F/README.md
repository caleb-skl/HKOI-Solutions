# PL17F — Frustrating Game

Source: La Salle–Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL17F). Time limit 1.000 s, memory 256 MB. (The problem statement is © La Salle-Pui Ching Programming Challenge.) The group list gives this task the stale title "Lucky Number (2006 P.C.)"; the page title is "Frustrating Game" and governs. (The statement's worked example cites "a white ball numbered 5" where balls 6 and 7 are meant — a typo; the rule is unambiguous.)

## Problem

N balls in a row are red or blue. A spell chooses exactly R red and B blue balls and whitens them, but the chosen set's span (leftmost to rightmost chosen ball) may contain no ball whitened by an earlier spell. Decide whether all balls can be whitened, and if so output a valid chronological sequence of spells (any valid sequence is accepted).

## Answer

`solution.cpp` (C++20). The last spell's balls must be consecutive — every other ball is already white, so nothing may lie inside its span. Reversing time, the process is therefore: repeatedly delete a contiguous block of exactly R reds and B blues from the current sequence. The counts (#red = R·S, #blue = B·S for some S) are necessary, and they are also sufficient: in any string with those counts, the S disjoint consecutive blocks of length R + B have red counts summing to exactly R·S, so one block — and hence, sliding one step at a time, some window — contains exactly R reds and can be deleted; induction finishes. The construction sweeps left to right with a stack, deleting a valid top block whenever one forms (the stack stays free of deletable windows, so it ends empty exactly when the counts are proportional); the forward spell order is the reverse of the deletion order. O(N).

## Verification

All three samples produce valid sequences / NO as required (each emitted sequence is re-simulated forward in testing: colours, counts per spell, and the no-white-in-span rule all checked). The deletion characterisation and the greedy were verified against brute-force search over deletion sequences for every string with matching counts up to length 15 across (R, B) ∈ {(1,1), (2,1), (1,2), (2,2), (3,1), (1,3), (2,3), (3,2)} — no disagreement.
