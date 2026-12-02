# NP1513 鬥地主 (Landlords / Dou Dizhu)

Source: CSP-JS-and-NOIP group, NP1513. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1513 — file I/O: `landlords.in` / `landlords.out`. Limits: 2 s, 512 MB.

## Problem

For each of $T$ hands of $n$ cards from a 54-card deck (ranks $3 < 4 < \dots < K < A < 2 < $ small joker $<$ big joker; suits are irrelevant), find the minimum number of plays that empties the hand. The legal plays are: rocket (both jokers), bomb (four of a rank), single, pair, triple, triple with a single card, triple with a pair, single straight (5+ consecutive ranks), pair straight (3+ consecutive pairs), triple straight (2+ consecutive triples) — straights exclude 2 and the jokers — and four-with-two (a four plus any two single cards, or plus two pairs). The test data guarantees the hands are randomly generated; $n \le 23$ ($T = 100$ for $n \le 15$, $T = 10$ above).

Samples: an 8-card hand (straight 7–J, a single 5, a pair of aces) takes 3 plays; a 17-card hand built around four queens takes 6.

## Answer

Exact search over the count vector (15 ranks). Take the lowest rank $r$ that still has cards and branch over **every** legal play that uses a card of rank $r$: as the main body (single, pair, triple, bomb, triple+single, triple+pair, four-with-two in both wing forms, rocket, and every straight starting at $r$ — a straight covering $r$ must start at $r$, since all lower ranks are empty) or as a wing of a triple or four at a higher rank. Memoise on the count vector packed in base 5. The two pairs of a four-with-two are read as two distinct ranks, the standard reading. Random hands keep the reachable state space tiny: 10 hands of 23 cards and 100 hands of 15 cards each solve in a few milliseconds in total.

Verification: both samples reproduce; 120 random small hands matched an independent brute force that enumerates all legal plays from their definitions and runs a separate DP; a maximally structured 23-card hand (seven triples plus a pair) correctly resolves to 2 plays (one triple straight plus the pair).
