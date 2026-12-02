# PL24J Josephus Went Wrong

Source: La-Salle-Pui-Ching-PC group, PL24J. (The problem statement is © La Salle-Pui Ching Programming Challenge.)
Problem page: https://judge.hkoi.org/task/PL24J — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

$N$ soldiers ($2 \le N \le 10^{18}$) stand in a circle numbered $1..N$ clockwise. Soldier 1 starts holding both knives: L (strikes the first alive soldier counterclockwise) and R (clockwise). Each round, both knife-holders strike simultaneously; then each holder who is still alive passes his knife one alive-step in the same direction. A knife whose holder dies is lost. The process stops when one soldier remains or no alive soldier holds a knife. Print the number of survivors — which can be 0, when the last two holders kill each other in the same round.

Samples: $N = 5 \to 1$ and $N = 4 \to 1$.

## Answer

Simulating round by round is impossible at $N = 10^{18}$, but the process collapses to a small exact state machine:

- **Single-holder state** on $M$ soldiers: if $M \le 4$ the answer is 1. Otherwise the first round kills the holder's two neighbours and the two knives separate, giving a two-holder state with $M_c = M - 2$ alive, a middle arc of $p = M - 5$ soldiers between the holders on the contested side, and a safe arc of $q = 1$ behind them.
- **Two-holder state** $(M_c, p, q)$: while both holders keep striking into the middle arc, each block of 4 middle soldiers costs exactly 4 rounds and moves 2 soldiers to the safe arc, so fast-forward $j = \lfloor p/4 \rfloor$ rounds ($M_c \mathrel{-}= 2j$, $q \mathrel{+}= 2j$, $p \mathrel{-}= 4j$). The remainder $p \in \{0, 1, 2, 3\}$ is then resolved directly:
  - $p = 0$: the holders are adjacent and kill each other — answer $M_c - 2$.
  - $p = 1$: the middle soldier dies and the holders swap knives — continue from $(M_c - 1, q, 0)$.
  - $p = 2$: both middle soldiers die and the holders swap knives — continue from $(M_c - 2, q, 0)$.
  - $p = 3$: both knives land on the single middle soldier — a fresh single-holder game on $M_c - 2$ soldiers.

Two closed-form consequences: $N \equiv 1 \pmod 4$ gives $(N - 3)/2$ survivors, and $N \equiv 0 \pmod 4$ reduces to the single-holder game on $N/2$. The loop runs in $O(\log N)$ iterations.

Verification: the state machine was checked against a direct linked-list simulation of the process for **every** $N = 2..2000$ (0 disagreements), and the filed C++ against the machine on random $N$ up to $10^6$ plus boundary values $10^{18}$, $10^{18} - 1$, etc. (0 disagreements). Both samples reproduce.
