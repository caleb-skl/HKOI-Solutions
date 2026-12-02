# PL24L Look left? Look right?

Source: La-Salle-Pui-Ching-PC group, PL24L. (The problem statement is © La Salle-Pui Ching Programming Challenge.)
Problem page: https://judge.hkoi.org/task/PL24L — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

Lanes $0..N{+}1$ ($1 \le N \le 10^5$); lane $i$ ($1..N$) has one car arriving at time $T_i$. You start on lane 0 at time 0 and only move forward. At lane $i-1$ at time $t$ you choose L or R for the step onto lane $i$: if you choose L and $T_i \in [t+1, t+4]$, you wait and step onto lane $i$ at time $T_i + 1$; otherwise you step at $t + 1$. You are hit iff you are still on lane $i$ at time $T_i$ — you stepped onto lane $i$ at a time $\le T_i$ but step off it after $T_i$ (stepping off exactly at $T_i$ is safe). Output any safe L/R string of length $N$, or `Impossible`.

Samples: $N = 3$, $T = [1, 5, 5]$ → `LRR` (`LLL` is also valid; `LRL` is hit on lane 2); $N = 10$, all $T_i = 8$ → `Impossible`.

## Answer

Track the **delay** $d_i = (\text{arrival time at lane } i) - i$, and write $s_i = T_i - i$. The rules collapse to:

- keep (R, or L without trigger): $d$ unchanged;
- wait (L, triggers iff $d \in [s_{i+1} - 3,\ s_{i+1}]$): $d$ becomes $s_{i+1} + 1$;
- hit on lane $i$ iff $d_i \le s_i$ and $d_{i+1} \ge s_i$ — in particular arriving with $d_i = s_i$ is always fatal, and while $d_i < s_i$ the next delay must stay $< s_i$;
- the final step off lane $N$ is safe iff $d_N \ne s_N$.

A forward reachable-set DP over delays with parent pointers reconstructs one valid string. The plain set DP is too slow in the worst case — for $T_i = 3i$ or $4i$ the reachable set grows by one stale delay per lane — so the DP prunes **inert** delays: a delay is inert at lane $i$ if no future $s_j$ ($j > i$) lies in $[d, d+3]$, meaning it can never trigger another wait. An inert delay can only finish by keeping forever, which works iff it avoids every future $s_j$; all working inert delays are interchangeable, so at most one is kept (inert delays that do meet a future $s_j$ are dropped). With pruning, $N = 10^5$ runs in ~0.2 s on the adversarial families $T_i = 3i$, $4i$ and on random data.

Verification: both samples reproduce (sample 1 gives the printed `LRR`); 400 random small cases ($N \le 9$, $T_i \le 12$) agreed with a brute force over all $2^N$ strings simulated literally from the statement, and every large test output was re-checked with the same literal simulator.
