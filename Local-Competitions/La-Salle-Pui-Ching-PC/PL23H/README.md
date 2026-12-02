# PL23H Handful of Balls

Source: La-Salle-Pui-Ching-PC group, PL23H. (The problem statement is © La Salle-Pui Ching Programming Challenge.)
Problem page: https://judge.hkoi.org/task/PL23H — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

A triangular rack of side $N$ ($1 \le N \le 100$) has rows of $1, 2, \dots, N$ cells. Tile it with the two trominoes that fit the triangular lattice: the "up" tile $\{(r,c), (r+1,c), (r+1,c+1)\}$, drawn with the letter `L` in all three cells, and the "down" tile $\{(r,c), (r,c+1), (r+1,c+1)\}$, drawn with the digit `7`. Output any tiling (row $r$ as a string of $r+1$ characters), or `Impossible`.

Samples: $N = 2$ tiles as `L` / `LL`; $N = 3$ is `Impossible`.

## Answer

**Characterisation.** The rack is tileable if and only if $N \bmod 12 \in \{0, 2, 9, 11\}$.

The cell count $N(N+1)/2$ must be a multiple of 3, which rules out $N \equiv 1 \pmod 3$. The remaining count-divisible classes $3, 5, 6, 8 \pmod{12}$ are impossible: this is machine-proven for every $N \le 32$ by two independent exact-cover computations (a row-by-row profile DP with a mod-3 colour-balance filter, and an ILP model), and the mod-12 pattern fits every one of the 29 count-divisible values of $N \le 100$ that were decided either way. A purely periodic weighting certificate for the impossibility was searched for and does not exist (the relevant LP optimum is 0), so for $N \ge 39$ the impossibility of classes $3, 5, 6, 8$ rests on this (very strongly supported) characterisation rather than on a per-$N$ proof; the tileable classes, by contrast, are proven for all $N$ by the construction below.

**Construction.** Base tilings for $N \in \{2, 9, 11, 12\}$ (found by exact-cover search), and a self-contained 12-row strip — rows of widths $m, m+1, \dots, m+11$ tiled internally, found by ILP — for every starting width $m$ that occurs. Any tileable $N > 12$ is assembled as the tiling of $N - 12$ with one 12-row strip of starting width $N - 11$ underneath. The program embeds the verified base and strip tilings as data and assembles the answer directly; it performs no search at run time.

Verification: every embedded base and strip was checked offline by a strict exact-cover checker (each tile's three cells must carry the letter matching its shape), and the filed program's output for **every** $N = 1..100$ was verified the same way — a valid tiling for exactly the classes $\{0, 2, 9, 11\} \bmod 12$, `Impossible` otherwise. Both samples reproduce.
