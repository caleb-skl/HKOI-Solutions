# M1524 Card Game

Source: [HKOI Online Judge — M1524](https://judge.hkoi.org/task/M1524) · Standard I/O.

## Problem

"Fire and Ice" is a two-player card game. Alice (h_a hp) moves first against Bob (h_b hp); players alternate turns, each turn playing one card or doing nothing; a player reduced to 0 hp or less loses immediately. A Fire card deals its damage to the opponent. An Ice card deals its damage and forbids the opponent from playing cards on his next two turns; playing a second Ice overwrites the first one's remaining block (the counter is reset to 2, not added). Alice knows Bob's M cards; her own N cards may not suffice against optimal Bob, so she can buy cards from a shop offering K distinct cards (one copy each). Find the minimum number of cards she must buy to have a forced win, or −1 if impossible. (N, M, K up to 10^5; hp and damages up to 10^9.)

## Answer

[solution.cpp](solution.cpp).

*No Ice anywhere* — the game is a pure race: playing cards in descending damage order is optimal for both sides (it maximises every prefix of dealt damage, and there is no other interaction). With kill turns tA (first t where Alice's prefix sum ≥ h_b) and tB (likewise for Bob vs h_a), Alice wins iff tA ≤ tB. For any purchase count v, buying the v largest shop cards is optimal, and winning is monotone in v, so binary search gives the minimum. This path handles the full 10^5 constraints (measured 0.29 s at maximum size).

*With Ice* — an exact game DP over (Fire/Ice cards used by each player, both block counters, side to move): on each turn a player chooses to play their next Fire or next Ice card, both sequences in descending damage order (playing a card dominates passing; descending order maximises every damage prefix; only the Fire-vs-Ice choice and its timing are strategic). Purchases are searched over subsets in increasing size for K ≤ 12; for larger K with Ice present, shop cards are tried in dominance order (damage descending, Ice first) by prefix — a heuristic, and the DP itself is exponential in the hand sizes in the worst case, so the general path is intended for small/medium instances.

The DP model was validated against an exact attractor computation of the full game (arbitrary card order, voluntary passes allowed, draws solved exactly) on 360 random small games including purchases — 0 mismatches. Samples: → 1 and → −1.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
