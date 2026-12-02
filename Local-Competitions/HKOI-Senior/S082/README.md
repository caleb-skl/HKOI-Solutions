# S082 — Shy Tortoise

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S082). Time limit 2.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N tortoises face '>' or '<'. Each round, every adjacent face-to-face pair (exactly the pattern '><') both turn, simultaneously. The process runs until no '><' remains. For queried tortoises, output their final directions and their total numbers of turns.

## Answer

`solution.cpp` (C++20). With the height function h_i = (#< among the first i) − (#> among the first i), a flip at pair (i, i+1) raises h_i by 2 and changes nothing else. The process ends exactly when h becomes the tent function tent_i = min(i, 2C − i), where C is the total number of '<' — the unique ±1-step mountain with the same endpoints — so edge i flips (tent_i − h_i)/2 times in total. Tortoise j turns flips_{j−1} + flips_j times and ends facing '<' iff j ≤ C. One pass computes everything; queries are O(1).

## Verification

The sample (including its round-by-round table and the turn counts 3, 5, 3) is reproduced. 300 random strings match naive round-by-round simulation, directions and turn counts alike.
