# M0613 Mahjong

Source: [HKOI Online Judge — M0613](https://judge.hkoi.org/task/M0613) · Standard I/O · Time limit 5.000 s · Memory limit 256 MB.

## Problem

Simplified Mahjong with one suit: ranks 1–9, 12 copies of each, 108 pieces in total. A winning hand of 14 is four sets (a pong — three of a kind — or a chow — three consecutive ranks) plus a pair; there are no special hands. Given a 14-piece hand (a string of digits) and the pieces already discarded (a second string, possibly empty), choose one piece to discard so that the remaining 13 maximise the probability of winning on the next draw, every unseen piece being equally likely. Print the discard (smallest on a tie), then the sorted list of ranks that would win if drawn, concatenated without spaces (a rank is listed only if a copy of it remains unseen).

Samples: hand `11122211198765`, discards `449` → discard `9`, winning draws `58`; same hand, discards `59544` → discard `1`, winning draws `47`.

## Answer

[solution.cpp](solution.cpp). For each candidate discard, test every rank r with copies remaining (12 − in hand − discarded; the discarded piece comes from the hand, so this count is the same before and after discarding) by adding it to the 13 and checking the win: try each pair, then greedily remove triplets and chows in ascending rank order, which is exact for a single suit. The discard's score is the total remaining copies of its winning ranks. Verified against a recursive-decomposition win checker on 80 random hands (0 mismatches); both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
