# PL19G — Guessing Game

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL19G). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

W is drawn uniformly from 1..100. Xayah has guessed X and Yasuo has guessed Y (X ≠ Y). Guess a third number Z, different from both, maximising the probability of being the strictly closest to W (if two or more players tie for closest, nobody wins). Any maximising Z is accepted.

Sample: 20 81 → 79.

## Answer

`solution.cpp` (C++17). Brute force: for each of the at most 98 legal candidates Z, count the W ∈ [1, 100] with |W − Z| < |W − X| and |W − Z| < |W − Y|, and output the first Z attaining the maximum count.

## Verification

For the sample input the solver outputs 21, which wins for exactly 30 values of W — the same maximum as the printed sample answer 79. Exhaustively checked over all 9,900 ordered pairs (X, Y): the output is always a legal Z attaining the maximum win count.
