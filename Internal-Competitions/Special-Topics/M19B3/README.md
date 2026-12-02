# M19B3 Blokus Duo / Elimination

Source: Internal Competitions / Special Topics — M19B3 Blokus Duo / Elimination (2019 Training Camp / AI Competition). Strategy-submission task, C++ only, 55.000 s / 8192 MB as printed.

## Problem — as printed on the judge page

This page has **no statement at all**: no rules, no format, no samples. Its entire body is the completed double-elimination bracket of the 2019 competition (10 teams; Telamath won the final, match (18), against realteam1; the conditional replay match (19) was not needed). The game itself is the same Blokus Duo as M19B1 (Blokus Duo / Testing): per the introduction slides downloaded from that page, the elimination stage reuses the seeding-stage programs — a team may change its program only when it drops to the losers' bracket — and a series is won by winning the most pairs over 9 pairs (Win/Win or Win/Draw wins a pair; the 9th pair's score sum breaks a tie).

## Answer

`solution.cpp` is the same greedy strategy filed for M19B1 (the elimination stage plays the same game under the same framework): one-ply maximisation of placed squares plus own anchor-corner growth, opponent-corner shrinkage and blocking, with exact mobility counts from the framework's `GetValidMoves` in the endgame. It won 20/20 local games against the framework's benchmark Random strategy. See M19B1's README for the full rules summary (from that page's downloads) and the validation details.

File: `solution.cpp` (C++11, in the framework's strategy format).
