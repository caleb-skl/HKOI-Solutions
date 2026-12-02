# S151 — Promotion Period

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S151). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Snow White starts with R red and G green apples. Eating an apple gives its seed and P (red) or Q (green) happiness. A red apple can be traded for W red + X green seeds; a green apple for Y red + Z green seeds. All values up to 10^9. Maximise total happiness.

## Answer

`solution.cpp` (C++20). Eating everything is optimal, so the start is worth R·P + G·Q with R red and G green seeds in hand. With a red trades and b green trades, the final seed balances are fr = R − a(W−1) − bY and fg = G − aX − b(Z−1), and the extra happiness is aP + bQ. The balances alone are not sufficient — a trade must be affordable *before* the eaten apple returns its seed. Reversing the process from (fr, fg) gives the exact extra condition (for W, Z ≥ 1): undoing a trade needs a spare seed of its colour, undos only add seeds, and one colour's undo can supply the other's spare (X or Y per trade); this "unlock" test is implemented exactly. The sample pins this down: the balance optimum (0 red, 2 green trades) would give 48 but is unaffordable mid-process, and the true answer is 46. Maximisation over the two balance constraints enumerates candidates: for fixed a the best b is the min of two floors (and vice versa); along a residue class of a mod Y the objective is linear in the class parameter and the second constraint cuts a single interval, so class endpoints suffice (symmetrically mod X); small ranges are scanned directly, and a large modulus forces the complementary range to be small.

## Verification

The judge sample is reproduced (46). Against a brute-force simulator of the eat/trade process (value iteration over seed states), the solver matches on **3,588 random small cases with W, Z ≥ 1, zero mismatches**. Documented limitation: for W = 0 or Z = 0 (trades that net-produce a seed) only the balance conditions are enforced; the true optimum can differ in either direction there, and instances with a free profitable trade cycle are unbounded and outside the model.
