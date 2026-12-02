# PL24E Ekimae

Source: La-Salle-Pui-Ching-PC group, PL24E. (The problem statement is © La Salle-Pui Ching Programming Challenge.)
Problem page: https://judge.hkoi.org/task/PL24E — standard I/O. Limits: 0.5 s, 256 MB. Constructive problem: any valid sequence is accepted.

## Problem

Four corners — EKIMAE, JR, MAGNET, QFRONT. One crossing moves from a corner to any *other* corner, except that EKIMAE ↔ MAGNET is not directly crossable. Given start $X$, target $Y$ and $K$ ($1 \le K \le 1000$), output the corner after each of exactly $K$ crossings, ending at $Y$, or `Impossible`.

Samples: JR → JR in 3 (e.g. QFRONT, MAGNET, JR); MAGNET → EKIMAE in 1 is Impossible.

## Answer

The graph is $K_4$ minus one edge, so this is a tiny reachability DP: track the set of reachable corners after each step count up to $K$, remembering one predecessor per (step, corner), and reconstruct the walk backwards from $(K, Y)$ if reachable.

Verification: both samples are satisfied (the first with a different but valid sequence). Exhaustively checked for all $(X, Y)$ pairs and $K \le 8$: every emitted sequence is a valid walk of length $K$ ending at $Y$, and `Impossible` is printed exactly when no such walk exists.
