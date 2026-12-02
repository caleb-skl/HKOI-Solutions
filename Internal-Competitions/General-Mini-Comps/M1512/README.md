# M1512 2048 Game

Source: [HKOI Online Judge — M1512](https://judge.hkoi.org/task/M1512) · Standard I/O.

## Problem

A deck of numbers (powers of two) evolves in turns: each turn a new 2 is given, and you may repeatedly merge two identical numbers into their sum (including numbers just merged). Given a target multiset (T ≤ 5 scenarios, N ≤ 30 elements, 2 ≤ a_i ≤ 2^20), decide whether it can be exactly the deck at the end of some turn. Output `Possible` / `Impossible` per scenario.

The samples force the turn order: the new 2 must arrive *after* the merging of the existing deck (equivalently, a just-received 2 cannot be merged in the turn it arrives) — otherwise {4} would be obtainable in two turns (receive, receive, merge), but the sample declares {4} impossible, while {2, 4} is possible (merge the two old 2s, then the new 2 arrives).

## Answer

[solution.cpp](solution.cpp). The obtainable end-of-turn decks are exactly the multisets of powers of two that **contain at least one 2**. Every end-of-turn deck contains the just-arrived 2. Conversely, induction on the total sum 2t: given a target M with sum 2t containing a 2, write M = C(S) + {2} where S is obtainable with sum 2(t−1): if M contains another 2, take S = M − {2}; otherwise split one element 2^e (e ≥ 2) of M − {2} into {2, 2, 4, …, 2^(e−1)} to form S (which contains 2s, hence is obtainable by induction), and merge those pieces back into 2^e. Since every a_i is a power of two ≥ 2, the sum is automatically even, so the criterion is simply: some a_i equals 2.

Validated against a BFS simulation of the game for every multiset with sum ≤ 16 (35 multisets, 0 mismatches). Samples: {2, 4} → Possible; {4} → Impossible.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
