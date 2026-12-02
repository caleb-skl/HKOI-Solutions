# T103 Tiles

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T103). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

An N × N board (N ≤ 1000) of white (0) and black (1) real tiles must be turned into a given target pattern. A move chooses M (1 ≤ M ≤ N) and slides the M × M square touching the two river sides (bottom and right) one cell down and one cell right; real tiles carried off the board change a cleanliness value by +1 (white) or −1 (black), and the vacated cells (the square's top row and left column) are filled with fake tiles of freely chosen colours, which never affect cleanliness. Maximise the cleanliness value at the moment the board first shows the target pattern. Time limit 1 s, memory 256 MB.

Sample: the 4 × 4 instance in the statement has answer −2 (achieved by M = 2, then M = 4).

## Answer

A move with B = N − M shifts exactly the tiles currently on cells with min(i, j) ≥ B. Induction on the move sequence shows the depth order is invariant: if tile t2 starts at depth min(i, j) at least that of t1, then every move shifting t1 also shifts t2. Hence all tiles starting at the same depth a share one common shift s_a, and s_a is non-decreasing in a. Given the shifts, a tile at (i, j) survives iff s_a ≤ N − 1 − max(i, j), landing at (i + s_a, j + s_a) — feasible only when the target colour there equals its own; otherwise it is discarded and scores its value (+1 white, −1 black). The problem therefore becomes: choose a non-decreasing sequence (s_a) maximising the total discard value, with per-(depth, shift) feasibility given by colour mismatches along diagonals and discard values by sorting each depth's tiles by their survival limits — a DP over depths with prefix maxima over shifts.

Validation: the sample reproduces (−2), and 36 randomised small boards (N = 2 and N = 3) match a breadth-first search over the full game state (tile colours and real/fake flags, all move sizes and all fake-colour choices). Nothing was submitted to the judge; solutions are written and tested locally only.
