# PL24I Inseparable

Source: La-Salle-Pui-Ching-PC group, PL24I. (The problem statement is © La Salle-Pui Ching Programming Challenge.)
Problem page: https://judge.hkoi.org/task/PL24I — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

$N$ black chips occupy cells $1..N$ and $N$ white chips occupy cells $N{+}1..2N$ ($3 \le N \le 10000$). A move chooses an occupied adjacent pair $(S, S{+}1)$ and an empty adjacent pair $(T, T{+}1)$ and moves both chips, preserving order. Using at most $N$ moves and only cells $-20000..40001$, reach a position where some $2N$ consecutive cells alternate in colour, starting with a white chip. Output the moves. (The statement guarantees this is always possible.)

Samples: $N = 3$ → `1 7 / 6 9 / 3 6`; $N = 4$ → `6 -1 / 3 6 / 0 3 / 7 0`.

## Answer — partial (search-based; verified for small $N$ only)

**Status: the filed solution is a search, verified correct for $N = 3..10$ only. It does not solve the full range $N \le 10000$ within the time limit.** What is established:

- **Chain solutions.** Call a move sequence a *chain* if every move fills the currently empty pair, so the empty pair travels. With the hole starting at $(-1, 0)$ the final block is cells $-1..2N{-}2$; chain solutions exist for every $N = 4..11$ tested (the printed sample for $N = 4$ is one). $N = 3$ has **no** chain solution from either side (both searches exhausted); the code hardcodes the sample's own 3-move sequence for $N = 3$.
- **Two-rotation structure.** Every chain found decomposes into: *rotation 1*, alternating (W,W) and (B,B) domino moves that interleave the two colour blocks, followed by *rotation 2*, which cycles the remaining "bad pairs" (a mixed pair is bad iff it is (W,B) at an even start or (B,W) at an odd start). Rotation 2 must visit bad pairs in an order that alternates position parity, so each (W,B) pair lands on an odd start and each (B,W) pair on an even start. A rotation-restricted DFS on this structure solves $N = 4..11$ but the model is too restrictive beyond that (e.g. $N = 6$'s chain uses a (W,W) source off the stride-3 ladder).
- **Filed algorithm.** A best-first chain search: state = board + hole position, priority = moves so far + minimum mismatch over all length-$2N$ windows. Verified against an independent move simulator for $N = 3..10$ (all valid, exactly $N$ moves, alternating window reached); $N = 10$ already takes ~14 s and $N = 11$ exceeds 30 s, so the search does not scale. General IDA*/A* attempts did no better ($N \le 9$). A closed-form construction for all $N$ was not found; the two-rotation structure above is the documented starting point.

Verification: both samples reproduce (sample 2 exactly, move for move); every output for $N = 3..10$ was replayed by an independent simulator checking source occupancy, destination emptiness, move count and the final alternating window.
