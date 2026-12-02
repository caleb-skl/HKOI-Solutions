# T171 Optimal Bowing

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T171). Standard stdin/stdout task. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A piece has N notes; note i has duration 1/a_i of a whole note (1 ≤ a_i ≤ 10, N ≤ 2000). A note is played with a down-bow (d) or an up-bow (u), using a length of bow proportional to its duration: if a whole note uses bow length L, note i uses L/a_i, so all notes sound equally loud and L is the loudness. Output a bowing of maximum loudness; the full score requires the lexicographically smallest optimal bowing (d < u), any other optimal bowing scores 80%.

The statement never says where the bow starts. The sample explanations mention an initial position ("the middle of the bow" for sample 1, "the bottom of the bow" for sample 2), and the only model consistent with both sample outputs is that **the initial position is chosen optimally for each bowing**: a bowing with signed steps ±1/a_i has partial sums S_0 = 0, S_1, …, S_N, the bow must stay within its length, so the largest feasible loudness is L = 1 / (max S_k − min S_k), attained by starting at −min S_k. (With a fixed start at the bottom, sample 2's answer "duduu" would be infeasible — it ends at −31L/360.) Under this model both samples check out exactly: sample 1 (2, 1, 2) has optimal L = 1, achieved by dud and udu, lexicographically smallest "dud" with start exactly 1/2; sample 2 (1, 9, 8, 10, 1) has optimal L = 10/11, achieved by duduu and ududd, lexicographically smallest "duduu" (its start is 31/396 of the bow from the bottom end, so the printed "the bottom" is loose, but the output matches).

## Answer

Scale all steps by lcm(1, …, 10) = 2520, making them integers v_i = 2520/a_i. Minimising the range of the partial sums is then an integer problem: find the smallest window width W such that the walk can be kept inside [0, W] by a suitable choice of start offset and signs. A centre-seeking greedy shows W ≤ 2·max v_i always suffices, and feasibility of a given W is a backward DP over positions in the window (B_i(r) = whether steps i+1..N can be completed from position r), so the minimal W is found by binary search. The lexicographically smallest optimal bowing is then built greedily: maintain the set of start offsets consistent with the chosen prefix and with a feasible completion (from the stored backward table), and at each note take 'd' if any consistent offset survives it, else 'u'.

Validation: both samples reproduce exactly, and 300 randomised small cases (N ≤ 11) match a brute-force search over all bowings using exact fractions. Nothing was submitted to the judge; solutions are written and tested locally only.
