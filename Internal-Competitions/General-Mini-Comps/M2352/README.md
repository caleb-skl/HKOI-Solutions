# M2352 Prisoners' Gamble

Source: [HKOI Online Judge — M2352](https://judge.hkoi.org/task/M2352) · Function task (C++17 only): implement `Guard(D, Q)`, returning the broadcast `std::vector<bool>`, and `Prisoner(D, Q, id, b)`, which may call the grader-provided `Open(drawer)` at most Q times (inside `Guard`, `Open` may be called any number of times). Time limit 1.000 s, memory 256 MB.

## Problem

D prisoners face D drawers containing a permutation of the numbers 1..D. Each prisoner may open at most Q drawers and must find the drawer holding their own number. Beforehand, a guard inspects all the drawers and broadcasts a single binary string of at most 1000 bits to everyone. The prisoners cannot communicate afterwards, and the calls may run in separate processes — no state is shared, so everything a prisoner knows must come from the broadcast. Devise a strategy that always wins.

Subtask 1 (10 points): D = 8, Q = 4. Subtask 2 (90 points): D = 100, Q = 25, with partial scoring by the worst-case broadcast length N: N ≤ 10 scores 90; 10 < N ≤ 200 scores 139.1 − 21.5 ln N; 200 < N ≤ 1000 scores 31 − 0.03 N; N > 1000 scores 0.

## Sample

```
D = 8, Q = 4, drawers 1..8 contain 6 5 3 1 7 8 2 4
Grader output: Accepted: 8 bits
```

(The example broadcast printed in the statement is explicitly "not necessarily meaningful"; only its length matters here.)

## Answer

[solution.cpp](solution.cpp) — Partition the drawers into G = ⌈D/Q⌉ consecutive groups of at most Q drawers each. The guard opens every drawer, and for each prisoner id in order 1..D broadcasts the index of the group containing the drawer that holds number id, encoded in exactly ⌈log₂ G⌉ bits (fixed width, 0 bits when G = 1). Prisoner id decodes its group index from the broadcast and opens every drawer in that group — at most Q opens — so it is guaranteed to find its number. The scheme is obviously correct: the broadcast pins down, for every prisoner, a set of ≤ Q drawers that certainly contains their number.

Bit counts: the broadcast is always D · ⌈log₂ G⌉ bits. For subtask 1 (D = 8, Q = 4): G = 2, so 1 bit per prisoner, 8 bits total — matching the sample's "Accepted: 8 bits". For subtask 2 (D = 100, Q = 25): G = 4, so 2 bits per prisoner, 200 bits worst case, which under the subtask's formula scores 139.1 − 21.5 · ln 200 ≈ 25.2 of the 90 points. (Shorter broadcasts, and hence higher subtask-2 scores, would need the broadcast to encode more than just a group index per prisoner; this archive takes the simple provably-correct scheme.) Both functions run in O(D) time; the guard opens each drawer exactly once.

Testing: a harness defining `Open` over a stored permutation, instrumenting each `Prisoner` call's opens. Subtask 1 verified over **all 40,320 permutations** of D = 8, Q = 4 (every prisoner finds its number within 4 opens; broadcast always exactly 8 bits), plus the statement's sample permutation. Subtask 2 verified over 2,000 random permutations of D = 100, Q = 25 (broadcast always exactly 200 bits; ≤ 25 opens each). Edge configurations verified exhaustively: D = 1, Q = 1 and D = 5, Q = 5 (G = 1, empty broadcast) and D = 7, Q = 3 (G = 3, 2 bits per prisoner, 14 bits). 558,449 prisoner runs checked in total, no failures.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
