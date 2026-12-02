# PL25J Jumping Game

Source: La-Salle-Pui-Ching-PC group, PL25J. (The problem statement is © the organiser, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PL25J — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

A starting block (position 0) is followed by $N$ platforms in a line. Platform $i$ is $A_i$ blocks wide ($A_i$ odd); its middle block is a scoring block; the gap before platform $i$ is $D_i$ blocks. Froggy makes exactly $N$ jumps, jump $i$ landing on platform $i$ with length (difference of block positions) at most $K_i$. Landing on a scoring block earns a point, but points count only if the game is completed. Output $-1$ if completion is impossible, otherwise the maximum achievable score. $N \le 2 \times 10^5$; $A_i, D_i, K_i \le 10^9$.

Samples: the figure instance scores 2; a too-short pair of jumps gives $-1$; a completable instance whose middles cannot both be used gives 0.

## Answer

Platform $i$ occupies $[l_i, r_i]$ with middle $m_i$. A backward pass computes $\mathrm{need}_i$, the leftmost landing on platform $i$ from which completion is still possible: $\mathrm{need}_N = l_N$ and $\mathrm{need}_i = \max(l_i, \mathrm{need}_{i+1} - K_{i+1})$; if any $\mathrm{need}_i > r_i$ the game is impossible.

The forward pass maintains, for each score $v$, the **maximum** reachable position $Q(v)$ on the current platform among strategies scoring at least $v$ points and landing at or beyond $\mathrm{need}$. $Q$ is a non-increasing step function of $v$, stored as breakpoints. Moving to the next platform: every position grows by $K_i$ (a lazy offset) and is capped at $r_i$; positions below $\mathrm{need}_i$ are dropped (a suffix); and if the middle $m_i$ is landable from some strategy — precisely when $Q(v) \ge m_i - K_i$ — the "take" transition raises $Q(v)$ to at least $m_i$ on the prefix $v \le v^* + 1$, where $v^*$ is the largest such $v$. Breakpoints only ever merge, so the whole algorithm is $O(N \log N)$. The answer is the largest $v$ surviving on platform $N$.

A simpler greedy — take the middle whenever landable, otherwise land far right — is **wrong**: taking an early middle can leave the frog too far left to reach the next two middles, losing two points to gain one (a concrete counterexample is in the research notes). The breakpoint DP above is the fix.

Verification: all three samples reproduce; 3,000 random small instances matched a brute-force DP over individual block positions.
