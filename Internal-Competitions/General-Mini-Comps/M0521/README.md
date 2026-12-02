# M0521 Big Two

Source: [HKOI Online Judge — M0521](https://judge.hkoi.org/task/M0521) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Given one hand of five different cards (rank A, 2–9, T, J, Q, K followed by suit D, C, H or S), print its power index: Straight = 1, Flush = 2, Full House = 3, Four of a kind = 4, Straight Flush = 5, Nothing = 0. A Straight is five ranks in an unbroken run, A low in A2345 and A high in TJQKA. The statement adds: "If a hand meets more than one of the above criteria, its power index is 5."

Sample: `9S TS JS QS KS` → `5`.

## Answer

[solution.cpp](solution.cpp). Direct evaluation of the criteria, with the multi-criteria rule applied literally. Note the rule can in practice only ever fire on a Straight Flush: a Flush has five distinct ranks (a suit contains each rank once), so a Flush can never coincide with a Full House or Four of a kind — the research summary's suggestion that those combinations would score 5 describes impossible hands. Verified on targeted cases (wheel and broadway straights, steel wheel, plain flush, full house, four of a kind) and 200 random hands against an independent implementation. The sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
