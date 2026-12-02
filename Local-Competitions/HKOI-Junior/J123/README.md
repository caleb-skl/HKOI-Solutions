# J123 Cheating Dice

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J123). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

In this liar's-dice game a guess (c, v) is worth 6c + v points and must be worth more than the previous guess. A guess is valid iff at least c of all the dice rolled show 1 or v (if v = 1, only the dice showing 1 count — 1s are wild). Given all 5N dice and the last guess, output the valid guess with the smallest worth; one is guaranteed to exist.

## Answer

Every worth W corresponds to exactly one guess with v ∈ {1..6}, namely v = (W − 1) mod 6 + 1 and c = (W − v)/6, so scan W upward from 6C + V + 1 and output the first guess whose required count the dice actually contain.

Validation: both samples reproduce, and 200 random dice configurations agree with an exhaustive search over all guesses. Nothing was submitted to the judge; solutions are written and tested locally only.
