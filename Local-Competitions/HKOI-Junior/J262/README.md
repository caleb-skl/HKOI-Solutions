# J262 Bowling Score Recovery

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J262). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A bowling variant: a frame is one ball if it knocks down all 10 pins (a strike, worth 30 points); otherwise two balls with total at most 10, worth 10 + (first ball) if the total is 10 (a spare) or the total itself (an open frame). The scoring system recorded only the N ≤ 10⁵ throws that knocked down at least one pin. Zero-pin throws may have occurred anywhere. Find the maximum possible total score.

Samples: (10, 3, 6, 4) → 49; (7, 3, 6, 7) → 30; (8, 2, 8, 2, 8) → 44.

## Answer

DP backwards over the recorded balls: start[i] is the best score for the suffix from ball i at a frame boundary, and mid[i][a] the best when the current frame's first ball was a. Transitions place ball i as a first ball (strike if 10), as a second ball (if the frame total stays ≤ 10), or insert a zero throw as either ball of a frame. The degenerate (0, 0) frame never helps and is excluded.

Validation: all three samples reproduce, and 300 random short sequences match a brute-force search over all frame parsings. Nothing was submitted to the judge; solutions are written and tested locally only.
