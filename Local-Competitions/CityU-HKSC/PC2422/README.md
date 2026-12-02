# PC2422 Child's Play

Source: CityU-HKSC group, PC2422. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2422 — standard I/O. Limits: 1 s, 256 MB.

## Problem

The brother stays at lamppost 1 until an unknown time $t_0 \ge 0$, then walks on lampposts $1..N$ moving to an adjacent lamppost every unit time (so he is at 2 at time $t_0 + 1$). Clues $(P_i, Q_i)$ state he was at $P_i$ at time $Q_i$. Interleaved `min` / `max` operations ask for the smallest / largest $t_0$ consistent with all clues so far (`inf` if unbounded, `bad` if the clues are inconsistent). $N$ up to $10^9$, up to $2 \times 10^5$ operations.

Samples: clues $(1,3)$, then $(3,5)$, then $(10,6)$ with queries give $1$, $3$, `bad`, `bad`; clues $(1,0), (1,1), (1,2), (1,3)$ give min $3$, max `inf`. (The page's explanation of the second clue is loosely worded — $t_0 = 1$ also satisfies the first two clues — but the printed answers agree with the model below.)

## Answer

A clue constrains $t_0$ as follows. If $P = 1$: either $t_0 \ge Q$ (still waiting), or $t_0 \le Q$ with $t_0 \equiv Q \pmod 2$ (position parity at time $Q$ is $1 + (Q - t_0)$, and step pairs can be wasted by bouncing anywhere, so distance and parity are also sufficient). If $P > 1$: necessarily $t_0 \le Q - P + 1$ and $t_0 \equiv Q - P + 1 \pmod 2$ (distance $Q - t_0 \ge P - 1$ plus the same parity condition; the direct walk then bounces at $P$).

So maintain: from $P > 1$ clues, an upper bound $U = \min(Q - P + 1)$ and a single parity $\pi$ (two different parities, or $U < 0$, mean `bad`); from $P = 1$ clues, the largest even time and largest odd time. Writing $Q_{\max}$ for the largest $P = 1$ clue time and $Q_{\text{opp}}$ for the largest one of opposite parity, the $P = 1$ clues together allow exactly $t \ge Q_{\max}$ (any parity) or $Q_{\text{opp}} < t < Q_{\max}$ with $t \equiv Q_{\max} \pmod 2$. Intersecting the two regions gives min and max; with no $P > 1$ clue the maximum is `inf`. Emptiness is checked after each clue and latches `bad`.

Verification: both samples reproduce; 40 random small operation sequences match a reachable-set DP over candidate $t_0$ values.
