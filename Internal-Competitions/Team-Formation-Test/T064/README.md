# T064 KC Fishing

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T064). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Interactive card game. Both players hold a deck of N ≤ 10,000 cards (a permutation of 1..N); our deck starts in order 1..N, C's deck is a fixed unknown permutation. Each round both reveal their top card: equal cards are removed from the game, different cards stay. Then C rotates the top m_i cards of his deck to the bottom and, if the revealed cards were different, moves his revealed card to the very bottom of the deck; we may likewise rotate our deck by any n_i after putting our revealed card back on top. Per round the judge sends C's revealed card, the result (0 different, 1 same, 2 game finished), and m_i; we reply with n_i. The score compares our round count with the official program's: ⌊K_official / K_contestant × M⌋ per test case.

Sample session: against C's deck (1, 5, 4, 2, 3) with m = 3, 1, 0, 1, 0, the official program finishes in 6 rounds.

## Answer

The mechanics were pinned down from the sample session (the page's own text extraction drops part of the protocol; the rendered page and the sample run agree on the three-reads-per-round protocol used here). C's end-of-round operation, applied to the sequence of cards labelled by their starting positions, is: pop the front label, rotate the rest left by max(m_i − 1, 0), and on a miss push the popped label onto the back. These label operations depend only on (m_i, result), never on the unknown cards, so the label at the front next round is computable in advance. Each round reveals which card carries the front label; when the next front label is already known, its card is brought to our top for a guaranteed match, and every miss teaches exactly one new label. Hence at most N misses and the game always ends within 2N rounds.

Validation: the strategy was played against a mock judge implementing the sample-verified mechanics, over 360 random games (N = 20, 50, 100; m_i uniform, all zero, all maximal, all one): it finished every game, averaging ≈ 2N − 5 rounds with worst case 2N − 2, and it reproduces the sample session's 6-round finish. Nothing was submitted to the judge; solutions are written and tested locally only.
