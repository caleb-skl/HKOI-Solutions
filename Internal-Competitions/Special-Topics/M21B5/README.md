# M21B5 OCaml Rock-paper-scissors Game

Source: Internal Competitions / Special Topics — M21B5 OCaml Rock-paper-scissors Game. Function task, OCaml only, 1.000 s / 256 MB.

## Problem

Two bots play rock-paper-scissors for n rounds; bot 1 cycles through the move list `l1`, bot 2 through `l2` (lengths 1–100, moves 'R'/'P'/'S'). Write `game : char list -> char list -> int -> int` returning the number of rounds bot 1 wins, for 0 ≤ n ≤ 10¹⁸. The page never prints the winning rules; the standard ones (Rock beats Scissors, Scissors beats Paper, Paper beats Rock; draws are not wins) are confirmed by both samples: game [P;P;S;R] [R;R;P;R] 100 = 75 (3 wins per 4-round period × 25) and game [P;P;R;S] [R] 123456789 = 61728395 (2 wins per period of 4, plus the first round of the remainder). The page's template driver reads the two move strings as lines of characters and then n.

## Answer

The pair of moves repeats with period lcm(|l1|, |l2|) ≤ lcm(99, 100) = 9900. Count wins in one period by direct simulation, multiply by n / period, and simulate the remaining n mod period rounds. All arithmetic fits OCaml's 63-bit `int` (n ≤ 10¹⁸). Verified locally with OCaml 4.14 against both samples, n = 0, the extreme n = 10¹⁸, and 100 randomised brute-force comparisons.

File: `solution.ml` (OCaml, in the judge's template format).
