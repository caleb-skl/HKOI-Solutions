# NP1323 華容道 (Hua Rong Dao)

Source: CSP-JS-and-NOIP group, NP1323. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1323 — file I/O: `puzzle.in` / `puzzle.out`. Limits: 1 s, 128 MB.

## Problem

On an $n \times m$ board ($n, m \le 30$) each cell is fixed (0) or movable (1); one movable cell is blank and the rest hold $1 \times 1$ pieces. A move slides a piece orthogonally adjacent to the blank into it. The fixed layout is shared by $q \le 500$ games; in game $i$ the blank starts at $(EX_i, EY_i)$, one specified movable piece starts at $(SX_i, SY_i)$, and it must be brought to the target cell $(TX_i, TY_i)$. Output the minimum number of moves per game, or $-1$ if impossible.

Sample: on a $3 \times 4$ board the two games answer 2 and $-1$ (in the second, the target cell is a leaf whose only movable neighbour is the target piece's own cell, so the piece can never enter it).

## Answer

Only the blank and the target piece matter; every other piece is identical filler. Any play splits into segments between consecutive moves of the target piece. To push the target from $s$ into a neighbouring cell $s'$, the blank must first travel from its current cell $e$ to $s'$ through the movable graph $G$ with $s$ removed (the target blocks its own cell), then swap once: cost $\text{dist}_{G-s}(e, s') + 1$, leaving the blank at $s$. So a game is a shortest path over *macro states* $(prev, curr)$ — ordered adjacent pairs meaning the target just moved $prev \to curr$ with the blank at $prev$.

Precomputation: for every directed edge $(s \to s')$, one BFS in $G - s$ starting at $s'$ gives $\text{dist}_{G-s}(s', \cdot)$ for all blank positions — at most $2E$ BFS runs. Each query is then a small Dijkstra over the macro states (at most $2E$ of them), seeded with the pushes available from $(S, E)$; the answer is the cheapest state $(\cdot, T)$, $0$ if $S = T$, and $-1$ when $T$ is unreachable.

Verification: the sample reproduces; 60 random small boards with random queries matched a BFS over the full (blank, target) state space.
