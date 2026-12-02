# M26CF Fingertip Mahjong

Source: [HKOI Online Judge — M26CF](https://judge.hkoi.org/task/M26CF) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Alice and Bob each hold a 4×9 board. There are 18 tile types — character tiles 一萬..九萬 (W1..W9) and circle tiles 一筒..九筒 (T1..T9) — four copies of each across the 72 cells. Alice's board is complete when every column j is all W[j]; Bob's when every column j is all T[j]. Rounds alternate, Alice first. The current player finds the smallest column of their own board that is not all their target tile (passing if there is none) and removes its bottom tile; that tile is inserted at the top of its home column (W[x] → Alice's column x, T[x] → Bob's column x). Inserting into the unique three-tile column ends the round; inserting into a full column pushes its bottom tile out, and that tile continues the chain. Output the number of rounds, the number of removed tiles, and the removed tiles in order (exact Chinese strings; the checker does not convert Simplified/Traditional).

Samples: (1) two boards each one tile away from complete → `1 / 2 / 一筒 一萬`; (2) stray 一筒 at Alice (1,6) and 六萬 at Bob (2,1) → `6 / 7 / 六萬 一筒 六萬 一筒 六萬 六萬 一筒`; (3) both boards already complete → `0 / 0`.

## Answer

[solution.cpp](solution.cpp). Direct simulation: each board is nine top-first columns; a round pops the source column's bottom tile, then repeatedly prepends the current tile to its home column, popping (and recording) the pushed-out bottom tile until the tile lands in the three-tile column. Tiles are handled as whole UTF-8 tokens, as the statement's hint advises. All three samples reproduce exactly. One judgement call: a player with no bad column passes, and that turn is counted as a round (the samples never exercise a pass, since a pass can only occur when one board is already complete).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
