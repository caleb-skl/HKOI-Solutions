# PC2511 Red Blue Candies

Source: CityU-HKSC group, PC2511. (The problem statement is © Hong Kong Olympiad in Informatics Organizing Committee, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PC2511 — standard I/O. Limits: 1 s, 256 MB.

## Problem

$N$ people share $R$ red and $B$ blue candies ($N, R, B \le 10^9$). Output `Possible: Same colours` if the candies can be split evenly (everyone gets the same number) with nobody receiving both colours; else `Possible: Mixed colours` if an even split exists at all; else `Impossible`.

Samples: $20\ 11\ 9$ → Same colours; $20\ 21\ 19$ → Mixed colours; $20\ 12\ 50$ → Impossible.

## Answer

An even split exists iff $N \mid R + B$, giving $k = (R+B)/N$ candies each. A single-colour split needs $x$ people taking $k$ reds each and the rest taking $k$ blues each, i.e. $R = xk$ — so it exists iff $k \mid R$ (the blue side then balances automatically).

Verification: all three samples reproduce; an exhaustive check over small $N, R, B$ (enumerating every person's red/blue split) agrees everywhere.
