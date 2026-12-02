# T092 The Golden Axe

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T092). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

There are N kinds of axes (N ≤ 200,000; the total number wanted is at most 2^60). Throwing an axe of kind i < N into the lake returns either one axe of a chosen kind in (i+1..N), or one axe of every kind in (i+1..N). Starting with a single axe of kind 1, and able to buy additional axes of kind N from a shop, end with exactly A_i axes of each kind i, minimising the number bought — or output −1 if impossible. Time limit 1 s, memory 256 MB.

Sample: A = (0, 1, 0, 1, 5) → 2 (three blanket throws, then buy two).

## Answer

Write y_h for the number of blanket throws of kind h and x_h for the targeted ones. Summing the per-kind balance equations shows the number bought is forced by the blanket counts alone: buys = ΣA − 1 − Σ_h y_h·(N−1−h), so minimising buys means maximising W = Σ_h y_h·(N−1−h). The targeted allocation exists iff for every kind j the implied x_j lies between two bounds, which reduces to a single per-kind cap y_h ≤ B_h with B_h = V_h + [h = 1] − A_h, where V_h = Σ_{l<h} ([l = 1] + Y_l − A_l) and Y_l is the blanket prefix sum. Increasing an earlier y_h only relaxes every later bound, so the greedy takes each y_h as large as possible subject to B_h and to the remaining budget ΣA − 1 for W (the buys ≥ 0 constraint); B_h < 0 means impossible. All arithmetic is done in __int128.

Validation: the sample reproduces, and the algorithm matches a breadth-first search over the exact game state on 847 randomised small instances (N ≤ 5, A_i ≤ 4), including the cases where all-blanket play overproduces kind N and targeted throws are required. Nothing was submitted to the judge; solutions are written and tested locally only.
