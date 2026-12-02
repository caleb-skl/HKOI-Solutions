# PL25K Keep Sorting

Source: La-Salle-Pui-Ching-PC group, PL25K. (The problem statement is © the organiser, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PL25K — standard I/O (special judge). Limits: 0.5 s, 256 MB.

## Problem

Given a permutation of length $3N$ ($N \le 10^5$), one operation sorts any subarray of length at most $2N$. Output the **minimum** number of operations that sorts the permutation, together with any attaining sequence of operations.

Samples: $[1,4,3,2,5,6]$ ($N = 2$) needs 1 operation; $[1,3,2,4,5,6,7,9,8]$ ($N = 3$) needs 2. (The printed sample explanations describe different, equally valid minimum sequences from the printed outputs — any minimum sequence is accepted.)

## Answer

Write $X = [1..N]$, $Y = [N+1..2N]$, $Z = [2N+1..3N]$; call values $1..N$ *S-values* and $2N+1..3N$ *L-values*. The minimum is:

- **0** if the permutation is already sorted.
- **1** iff the misplaced positions span at most $2N$ (sort exactly that span).
- **2** iff one of these constructions applies ($p$ = first position in $X$ with $A[p] \ne p$, $q$ = last position in $Z$ with $A[q] \ne q$):
  - **C2** — no L-value in $X$: sort $[N+1, 3N]$, then $[1, 2N]$.
  - **R** — with $k = \min(p, N)$, no value $\ge k + 2N$ in $X$: sort $[N+1, 3N]$, then $[k, k+2N-1]$.
  - **L** — $q \le 3N - 1$ and, with $k = \max(1, q - 2N + 1)$, no value $\le k - 1$ in $Z$: sort $[1, 2N]$, then $[k, k+2N-1]$.
  - **M** — with $k = \min(p, N)$, the rightmost S-value is at position $\le k + 2N - 1$: sort $[k, k+2N-1]$, then $[N+1, 3N]$.
  - **M′** — for some $k$ with $\max(1, q-2N+1) \le k \le \min(\text{leftmost L-value position}, N)$: sort $[k, k+2N-1]$, then $[1, 2N]$.
- **3** otherwise: sort $[1, 2N]$, then $[N+1, 3N]$, then $[1, 2N]$. This always works: after the second sort the last third holds exactly $\{2N+1..3N\}$ (every L-value is in the second window's range or its largest-$N$ part) and the first two thirds hold $\{1..2N\}$ as a multiset, so the third sort finishes.

In particular, 3 operations are needed only when some L-value sits in $X$ **and** some S-value sits in $Z$ and all five two-operation shapes are blocked.

Verification: the characterisation and the emitted sequences were checked against exhaustive BFS over all windows — all 720 permutations for $N = 2$, and thousands of random permutations for $N = 3$ and $N = 4$ — with the minimum count and the sortedness of the produced sequence confirmed in every case. Both samples attain their stated minima.
