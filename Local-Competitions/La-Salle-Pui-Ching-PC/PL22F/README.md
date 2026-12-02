# PL22F — Fall Guys

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL22F). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

N squads of 4 race (N ≤ 15); the i-th finisher scores 4N − i + 1 points, players who fall into the slime score 0. Normally the top M squads qualify, but if the M-th and (M+1)-th squads tie, the tied squads are all eliminated — unless the top M+1 squads are all tied, in which case all of them qualify. Given the F finishers so far (in order) and the S players already slimed, decide whether the set of qualifying squads is the same under every possible outcome of the remaining players.

## Answer

`solution.cpp` (C++17). A squad's qualification is monotone in its own score and antitone in every other squad's score (raising its score moves it out of any eliminated tie group; the identity A′ + E′ = A for the counts above/at its score makes this exact). Hence squad i *can qualify* iff it qualifies in its most favourable outcome — its own remaining players take the best remaining points and everyone else falls — and *can fail* iff it fails when its own players all fall and the others take the points. For the others, the number reaching a threshold is maximised greedily (next-best points to the squad with the smallest remaining need); i fails iff at least M others finish strictly above it, or at least M finish at-or-above it with at least one strictly above (trying each squad as the designated one to exceed). The set is determined iff no squad can both qualify and fail.

Note: the judge's printed explanation for sample 2 says the last squad-3 player would bring its squad to 26 points; by the printed scoring rule it is 24 + (12 − 10 + 1) = 27. The answer (No) is unaffected.

## Verification

Both samples reproduce. The decision procedure was checked against brute-force enumeration of all outcomes on 594 abstract small cases and the compiled program against 216 random race states in the real input format — 0 mismatches.
