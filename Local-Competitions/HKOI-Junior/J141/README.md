# J141 Phone Menu

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J141). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N pages stand in a circle, but only the first L(t) = min(N, M·(⌊t/T_m⌋ + 1)) are loaded at time t. Starting on page 1, a move to a neighbouring page takes T_s seconds; moving left from page 1 lands on the last loaded page, and moving right from the last loaded page lands on page 1. A move's destination must already be loaded when the move starts — the statement's worked example confirms this reading: in sample 1 the hop departs at t = 10, after pages 1–6 have loaded, and reaches page 6 at t = 11 (leaving earlier to arrive exactly at load time would give 10, not the sample's 11). Find the minimum time to reach page K. N ≤ 10⁹.

## Answer

An optimal route waits on page 1, optionally hops once to a frontier page, then walks monotonically to K — returning to page 1 or hopping twice is dominated by waiting and hopping once. Walking right is a release-time chain: the move onto page q starts no earlier than q's load time (⌈q/M⌉ − 1)·T_m and takes T_s; the resulting blocking term is linear in the batch index, so only the first and last batches can bind. The candidates are: walk right from page 1; hop to the first frontier ≥ K and walk down; hop to the frontier one batch or all batches below K and walk up (the two endpoints suffice, again by linearity). All are evaluated in O(1).

Validation: both samples reproduce, and 500 random small cases agree with a time-expanded Dijkstra implementing the same move semantics. (Two earlier formula versions failed this check — one used arrival-time semantics for the walk, one applied the last-batch term when K was already in the first batch.) Nothing was submitted to the judge; solutions are written and tested locally only.
