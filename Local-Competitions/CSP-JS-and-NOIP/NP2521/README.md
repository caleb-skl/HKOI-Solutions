# NP2521 — 糖果店 (candy)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2521). Time limit 1.000 s, memory 512 MB. File I/O: read from candy.in, write to candy.out. (The problem statement is © China Computer Federation.)

## Problem

n ≤ 10^5 candy types in unlimited stock; for type i the candies cost x_i, y_i, x_i, y_i, ... alternating. With m ≤ 10^18 yuan, maximise the number of candies bought.

## Answer

`solution.cpp` (C++20). Purchases from one type decompose into pairs costing x_i + y_i (2 candies) plus at most one single costing x_i. Pairs are unlimited, so every pair should come from a cheapest-pair type (P = min(x_i + y_i)); singles are at most one per type, so for s singles take the s cheapest x_i (prefix sums after sorting). The answer is max over s of s + 2·⌊(m − pref[s]) / P⌋.

## Verification

Both inline samples reproduced (4 and 8), and 200 random small instances match brute-force enumeration of per-type counts.
