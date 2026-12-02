# S252 — Digit Puzzle

Source: HKOI (Senior), Local Competitions — https://judge.hkoi.org/task/S252 (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given an operator string S of length N over {+, −, *} ending in '=', fill the blanks d_1 S_1 d_2 … S_N d_{N+1} with digits 1–9 so the left side (with * binding tighter than +/−, per the worked example) equals the single digit d_{N+1}. Output any valid assignment, or "Impossible".

## Answer

With precedence, the left side is a signed sum of block products, where blocks are the maximal *-runs. Setting every digit to 1 makes every block product 1, giving the sum D0 = (number of + blocks) − (number of − blocks), counting the leading block as +. Changing a single block's product from 1 to any v ∈ [1, 9] (one digit set to v, the rest 1) shifts the sum by +(v − 1) for a + block or −(v − 1) for a − block. Each block therefore contributes any shift in [0, 8] in its sign direction, independently, so the reachable sums form the whole interval [D0 − 8m, D0 + 8p] (p, m = numbers of +/− blocks). The puzzle is feasible iff this interval meets [1, 9]; the construction picks a target in the intersection and distributes the needed shift greedily over blocks of the matching sign (at most 8 per block).

Verified against the samples (the all-+ sample with 12 digits is impossible: minimum sum 12 > 9) and against exhaustive block-product DP on 200 random small strings, including re-evaluating every produced assignment.
