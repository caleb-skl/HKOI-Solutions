# S091 — Colored Balls

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S091). Time limit 1.000 s, memory 64 MB on some loads and 256 MB on others (the page itself varied between loads). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Peter and Chris alternately move (Peter first): draw red balls up to two if needed, throw two of their balls away, and the opponent gains one ball — the same colour if the thrown pair matched, otherwise the third colour. The game ends when, after a turn, Peter has exactly one ball and Chris none. Output the colour of Peter's last ball (R/G/B), N if the game never terminates, or U if the colour is uncertain.

## Answer

`solution.cpp` (C++20) is a closed form. Label colours R=0, G=1, B=2: the gained colour is −(x+y) mod 3 in both cases. Track the colour sums S_P, S_C (mod 3); drawn reds add 0. Every move subtracts its thrown pair-sum from both sums, so with T the total of all pair-sums, S_P(final) = S_P(0) − T and S_C(final) = S_C(0) − T. The hand sizes evolve independently of the choices and always reach the end state, where S_C(final) = 0 forces T = S_C(0); hence the last ball's colour is (S_P(0) − S_C(0)) mod 3 — the game always terminates and the colour is never uncertain, so N and U never occur under the stated rules.

## Verification

Both samples reproduced (R, B). Exhaustive game-tree search over 300 random small starting positions confirms every play sequence terminates with the colour given by the formula.
