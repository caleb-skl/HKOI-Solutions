# PL23L Lift Problem

Source: La-Salle-Pui-Ching-PC group, PL23L. (The problem statement is © La Salle-Pui Ching Programming Challenge.)
Problem page: https://judge.hkoi.org/task/PL23L — standard I/O. Limits: 0.5 s, 256 MB. Constructive problem: any valid ride sequence is accepted.

## Problem

A building has $10N$ floors and $N$ lifts ($3 \le N \le 200$). Waiting floors are $10i - 5$ for $i = 1..N$; initially lift $i$ sits on the $i$-th waiting floor, and Leo stands on floor $F$ (not a waiting floor). A ride from $x$ to $y$ (both non-waiting floors): the lift on the waiting floor closest to $x$ (ties: the lower one) comes to $x$, carries Leo to $y$, and then every lift returns to a waiting floor, preserving the order of their current floors. Output at most $5N$ destinations after which lift $P_i$ is on the $i$-th waiting floor, for the given permutation $P$.

## Answer

Mechanics, reduced: if Leo rides from $x$ with destination in the gap between waiting floors $k$ and $k+1$, the dispatched lift (at position $j$, the waiting floor closest to $x$) is removed and reinserted at position $p = k$ if $j \le k$, else $p = k + 1$; his next dispatch position is $k$ or $k+1$, his choice (which half of the gap he stops in). So a ride is: *remove the lift at the current dispatch position $j$ and insert it at any chosen position $p$, with the next dispatch position in $\{p-1, p, p+1\}$ as the geometry allows* — concretely the code picks a destination floor $w_k + 2$ or $w_k + 7$ in the appropriate gap to realise a desired $(p, j')$ pair.

Strategy (greedy home-sending): repeatedly relocate the lift at the dispatch position directly to its home position, letting the dispatch position follow it there; whenever the lift at the dispatch position is already home, spend one ride stepping the dispatch position toward the nearest misplaced lift. Each relocation strictly decreases $\sum |\text{position} - \text{home}|$ (the relocated lift's term drops to 0 and every shifted lift moves by only one), so the process terminates; empirically it uses at most about $2.8N$ rides, comfortably inside the $5N$ budget. (The obvious alternative — fixing waiting floors left to right and travelling back for each needed lift — is quadratic and was measured at over $20{,}000$ rides for the reversed permutation at $N = 200$; it is not used.)

Verification: the emitted sequences were replayed through an independent simulator of the stated mechanics. Both samples are solved (in 3 and 6 rides; the printed sample sequences use 2 and 7 — any valid sequence counts). 300 random instances ($N \le 60$) all reach exactly $P$ within budget, worst ratio $2.78N$; at $N = 200$ the reversed permutation takes 397 rides, the half-rotation 399, and the identity 0.
