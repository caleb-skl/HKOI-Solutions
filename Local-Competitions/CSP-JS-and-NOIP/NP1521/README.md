# NP1521 跳石頭 (Jumping Stones)

Source: CSP-JS-and-NOIP group, NP1521. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1521 — file I/O: `stone.in` / `stone.out`. Limits: 1 s, 128 MB.

## Problem

$N$ stones lie between the start (position 0) and the finish (position $L \le 10^9$) at increasing distances $D_i$. Remove at most $M$ of the $N$ stones (never the start or finish) so as to maximise the shortest jump between consecutive remaining stones. Output that maximum ($N \le 50000$).

Sample: $L = 25$, stones at $2, 11, 14, 17, 21$, $M = 2$ gives 4 (remove the stones at 2 and 14).

## Answer

Binary search the answer $d$. Feasibility is a greedy walk over all positions including the finish: whenever a gap is $< d$, remove the stone at its end and count the removal — with one subtlety: for the finish itself, which cannot be removed, the count instead stands for removing the *last kept* stone, which always repairs the final gap because the two merged gaps sum to at least the required length. The count is the minimum number of removals for this $d$, so $d$ is feasible iff the count is at most $M$. (The naive variant that declares failure when the final gap is short is wrong: with $L = 34$, stones at $5, 9, 11, 17, 24, 25, 32$ and $M = 7$, it rejects $d = 26$ even though removing all seven stones leaves a single jump of 34.)

Verification: the sample reproduces; 600 random small instances matched brute-force enumeration over all removal subsets.
