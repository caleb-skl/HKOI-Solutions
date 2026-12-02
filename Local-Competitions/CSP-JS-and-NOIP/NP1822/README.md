# NP1822 填數遊戲 (Number-Filling Game) — documentation only

Source: CSP-JS-and-NOIP group, NP1822. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1822 — file I/O: `game.in` / `game.out`. Limits: 1 s, 512 MB.

## Problem

Fill an $n \times m$ board with 0s and 1s. For a monotone path $P$ (moves R/D only) from $(0,0)$ to $(n-1, m-1)$, let $w(P)$ be its move string and $s(P)$ the string of digits along it. Count the fillings such that $w(P_1) > w(P_2)$ (lexicographically) implies $s(P_1) \le s(P_2)$, modulo $10^9 + 7$. Bounds (subtask image): $n \le 8$, $m \le 10^6$.

Printed samples: $2 \times 2 \to 12$, $3 \times 3 \to 112$, $5 \times 5 \to 7136$.

## Status: no general solution filed

This is the NOI 2018 problem; it is genuinely hard, and no correct general algorithm was reconstructed for this archive. What follows is verified about the literal statement (all counts below were computed in this archive by exhaustive enumeration):

- **All three printed samples agree with the literal rule.** $5 \times 5 = 7136$ was verified by enumerating all $86{,}400$ fillings that satisfy the necessary square inequalities (below) and testing every path pair.
- **Verified exact counts:** $(2, m) = 4 \cdot 3^{m-1}$; $(3,3) = 112$, $(3,4) = 336$, $(3,5) = 1008$, $(4,4) = 912$, $(4,5) = 2688$, $(5,5) = 7136$.
- **Necessary condition (not sufficient):** comparing two paths that differ by one R/D swap around a $2 \times 2$ square forces $a[i][j+1] \le a[i+1][j]$ for every square — each anti-diagonal is a non-decreasing chain, giving the upper bound $\prod (\text{diagonal length} + 1)$ ($144$ for $3 \times 3$, $86{,}400$ for $5 \times 5$).
- **Why the bound is not tight:** the all-pairs condition is strictly stronger than the adjacent-swap conditions once $n, m \ge 3$, because two paths need not be connected by a chain of swaps each increasing $w$. Concrete witness on $3 \times 3$: the filling `000 / 000 / 010` satisfies every square inequality, yet $P_1 = RDDR$ has $s(P_1) = 00010 > 00000 = s(P_2)$ for $P_2 = DRRD$ although $w(P_1) > w(P_2)$ — the two paths cross at $(1,1)$ and diverge with the wrong digits. Any correct algorithm must account for such crossing pairs; the intended solution is believed to be a transfer-matrix DP over anti-diagonals with a richer state than the diagonal pattern alone.
