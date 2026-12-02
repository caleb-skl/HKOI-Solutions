# S054 — Gift

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S054). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N students sit in a circle. Input line i+1 gives the label of the gift held by student i (the statement's input sentence is garbled; the diagram caption and sample explanation pin this meaning). In one pass every gift moves one student left (+1) or right (−1); a student unwraps their own gift the moment it reaches them. Find the minimum number of passes until every gift has reached its owner.

## Answer

`solution.cpp` (C++20). Gift g, initially held by s_g, reaches its owner exactly when the net displacement d satisfies d ≡ g − s_g (mod N). Let R be the set of required residues. Any walk's visited set on ℤ is an interval [−a, b]; residue r is covered iff b ≥ r or a ≥ N − r, and the cheapest walk visiting that interval costs min(2a + b, a + 2b). For fixed a the cheapest feasible b changes only at thresholds a = N − r, so evaluating a ∈ {0} ∪ {N − r} gives the optimum in O(N log N).

## Verification

The sample (R = {1, 2, 5}, answer 4 via a = 1, b = 2) is reproduced. 150 random permutations with N ≤ 8 match a BFS over (displacement mod N, delivered-gifts mask).
