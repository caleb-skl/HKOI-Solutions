# G255 — Gerrymandering

Source: HKGOI, Local Competitions (https://judge.hkoi.org/task/G255). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N = 2^p voters in a line (N ≤ 2^18), A_i = 1 if voter i supports Alice. A valid partition is any dyadic partition: recursively split an interval (l, r) at m = (l + r − 1)/2. Alice wins a district when its supporter count is at least half its length; her score is the total number of voters in districts she wins. Output the maximum score and one partition achieving it.

## Answer

`solution.cpp` (C++20). Segment-tree DP: best(node) = max(win ? length : 0, best(left) + best(right)). A won interval scores its full length, the absolute maximum for that interval, so a won node is never split in an optimal partition; a top-down pass re-emits the districts by taking any node whose "take whole" value attains its best.

(Sample 3's explanation lists (7, 8) as one district while the printed output splits it into (7, 7) and (8, 8); the score 14 is correct under either listing — a cosmetic inconsistency in the page, noted during research.)

## Verification

All three samples reproduced (scores 2, 4, 14 with valid partitions). 200 random instances (N ≤ 16) match a brute-force search over dyadic partitions, and every emitted partition was checked to cover [1, N] exactly with the claimed score.
