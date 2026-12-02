# G271 — Simple Poker

Source: HKGOI, Local Competitions (https://judge.hkoi.org/task/G271). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Alice and Bob each hold two cards (ranks 2–14, suits Spades > Hearts > Clubs > Diamonds; all four cards distinct). A pair beats a high-card hand. Within the same hand type, compare each hand's key card — for a pair, the higher-suit card of the pair's rank; for a high-card hand, the higher-rank card — first by rank, then by suit. Output the winner's name.

## Answer

`solution.cpp` (C++20). Build the key (isPair, keyRank, keySuit) for each hand and compare lexicographically; a draw is impossible because the key cards are distinct physical cards.

## Verification

All three samples reproduced. 300 random deals of four distinct cards match an independent implementation of the rules.
