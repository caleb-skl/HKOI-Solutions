# M19A2 Leave the Campus

Source: Internal Competitions / Brain Teasers — M19A2 Leave the Campus (2019 April Fool's Contest, author cmli). 1 s / 256 MB.

## Problem — two statement variants are in circulation

The judge serves two different statement texts for this task (both observed on 30 Nov 2026, with identical samples); per this archive's policy the live-last, self-consistent variant is implemented and the other is documented.

**Variant served most recently (four consecutive loads):** an H × W maze (2 ≤ H, W ≤ 9) is given as hex characters, one per cell, encoding that cell's walls with bits **1 = left, 2 = top, 4 = right, 8 = bottom** (verified against the page's legend image). The START is **outside** the grid, on the left of the first cell of the first row, and the END is outside, on the right of the last cell of the last row; there are no walls next to the START or the END, and the characters are consistent (shared walls agree). Output any sequence of moves (U/D/L/R) that walks from START to END in at most 100 steps without bumping into walls; at least one such sequence is guaranteed.

**Variant served on one earlier load:** H, W ≤ 50; the starting cell is (0, 0) and the destination is (H−1, W−1); output the shortest path, which is unique and at most 100 steps. Under this wording the printed sample output would be invalid (its net displacement is +10 columns against a destination in column 8), so this variant is inconsistent with its own sample.

Sample (both variants): the 6 × 9 grid `6B2A6B267 / 5B0E1A004 / 5B4757514 / 534D5D594 / 9492C3C7D / BCFDB8A8A` → `RDDDDRURDRRUUURRDDDLDRRRR` (25 moves: one to enter, 23 inside, one to exit).

## Answer

BFS the shortest route from (0, 0) to (H−1, W−1) treating a move as blocked when either side's wall bit is set, and wrap it in the entry and exit moves (`R` + path + `R`). On the sample the filed program outputs `RDDDDRURUUURRDRRDDDLDRRRR` — a different walk from the printed one but also 25 moves and valid at every step (the printed walk is not the only shortest one, which is exactly why the recent variant accepts any valid sequence).

File: `solution.cpp` (C++17).
