# J243 Neat Corridor

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J243). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A binary string of length N is neat if it has the form 0…01…1. Pressing ceiling light i toggles positions i…i+K−1. Output a minimum-size set of presses making the string neat (partial credit allows up to 10 extra presses), or −1 if impossible.

## Answer

Let x_i be the press parities and w⁰_j = S_j ⊕ S_{j−1}. Neatness with its single 0→1 transition at position τ is equivalent to x_j ⊕ x_{j−K} = w⁰_j ⊕ [j = τ] for all j. For each residue class mod K the x's form a chain determined by prefix XORs of w⁰, and every class except r0 = (N−K+1) mod K carries one consistency condition C_r (the XOR of w⁰ over the class) — feasibility holds iff at most one class other than r0 has C_r = 1. The transition τ must lie in that class (or in r0, or be absent when all conditions already hold); choosing τ flips the suffix of its class's chain from τ onward, so the best flip is found by scanning suffix gains. The program outputs the minimum number of presses and the press positions.

Validation: all four samples behave as required (sample 1 yields exactly the printed presses 1 3; sample 3 is impossible), and 250 random small instances match brute force over all press subsets for both the verdict and the minimum weight. Nothing was submitted to the judge; solutions are written and tested locally only.
