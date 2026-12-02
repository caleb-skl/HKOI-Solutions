# J163 Stone Game

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J163). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A move adds a stone to a pile with fewer than V stones or removes one from a pile with more than V; the player who cannot move loses. For each of Q rounds (same piles S_1…S_N, different V), with Alice moving first, name the winner. Bounds reach N, Q ≤ 10⁵ in the largest subtasks.

## Answer

Every legal move changes one pile by exactly 1 towards V, and a pile at V can never be touched again, so the game lasts exactly Σ|S_i − V| moves no matter how the players choose. Alice wins iff that total is odd. Sorting S with prefix sums answers each query's total with one binary search, and only its parity is needed.

Validation: the sample reproduces (Robo, Alice, Robo, Alice), and random small cases agree with the naive sum. Nothing was submitted to the judge; solutions are written and tested locally only.
