# J131 Strategy Steps

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J131). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

M players each write down 100 picks from {1, 3, 5}. In each round, a player whose pick was chosen by nobody else moves up that many steps (capped at the top, N); the game ends after the first round in which a player reaches the top. Output the number of rounds played and every player's final position. N ≤ 500, M ≤ 10000.

## Answer

Direct simulation: count the picks per round (only three values), advance the unique pickers, and stop after the first round that puts someone on step N. Note the judge page prints the sample inputs truncated; the visible rounds already decide both samples, and the simulation reproduces both outputs from them.

Validation: both samples reproduce from their visible rounds. Nothing was submitted to the judge; solutions are written and tested locally only.
