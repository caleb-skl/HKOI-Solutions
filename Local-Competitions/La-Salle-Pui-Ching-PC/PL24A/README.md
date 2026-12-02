# PL24A Ace Race

Source: La-Salle-Pui-Ching-PC group, PL24A. (The problem statement is © La Salle-Pui Ching Programming Challenge.)
Problem page: https://judge.hkoi.org/task/PL24A — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

A track of $N$ cells ($2 \le N \le 10^5$); start at cell 1, finish at cell $N$. Moving to an adjacent cell costs 2 seconds, or 1 second while a speed boost is active. A Speed Boost cell ($S\ t$), when activated (free, optional, reusable on each landing), grants a boost covering the next $t$ moves. Multiple boosts may be active at once and count down **in parallel — their durations do not stack**. A Jump Pad cell ($J\ d$) teleports you to cell $d$ in 1 second and removes all active boosts. Print the minimum time to reach cell $N$.

Samples: `[J 5, X, J 8, X, S 2, X, X, X]` → 4; `[X, X, S 2, S 1, X, J 1, X]` → 10.

## Answer

Because all active boosts count down together, the whole boost pool is summarised by its maximum remaining duration $m$: a move is fast iff $m \ge 1$, after a move $m \to \max(m-1, 0)$, and activating an $S\ t$ cell sets $m \to \max(m, t)$. The state is therefore (cell, $m$), but instead of an $N \times N$ grid the solution keeps, per cell, a Pareto frontier of (boost, time) pairs: a pair is useless if another pair at the same cell has at least as much boost and no greater time, since every continuation of the dominated pair is matched or beaten by the dominating one (walking costs depend only on the remaining boost, activation takes a max, jumps clear both to 0). Dijkstra over these frontier pairs — each cell's frontier is a map from $m$ to its best time, with times strictly increasing in $m$ — expands walking moves (cost 1 or 2), free activations, and 1-second jumps; the first time any pair at cell $N$ is popped, its time is optimal.

Verification: both samples reproduce (sample 2 also confirms the parallel-countdown rule: under a stacking reading the answer would be 9, not 10). Checked against an exact Dijkstra over the full (cell, boost) grid on 600 random small tracks, 0 mismatches. At $N = 10^5$ (all-boost tracks with random, maximal, and staggered durations, and mixed tracks) it runs in about 0.2 s.
