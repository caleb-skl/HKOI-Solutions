# I0922 - Mecho

Source: HKOI Judge — IOI 2009 "Mecho" (External Competitions / IOI). Time limit 1.000 s; memory limit 32 MB.

## Problem (as the samples force it to be read)

The N x N forest contains trees (T, impassable), grass (G), Mecho's start (M), his home (D) and honey squares (H). The page's prose is internally incoherent — it has the bees starting to spread only after Mecho starts moving, which would make his waiting time free and the answer unbounded, and its legend calls H merely "a square with honey". The two samples pin down the only consistent reading, which the archived program implements:

- The bees start from the H squares at time 0 and spread one square per minute through non-tree squares.
- Mecho waits W minutes at M (the bees spreading meanwhile), then moves S squares per minute. He may enter a square in the same minute the bees reach it; home (D) is safe; he must leave M before the bees reach M.
- Maximise W; output -1 if he cannot get home even with W = 0.

Evidence: in sample 1 the note says that after eating, Mecho takes the shortest path "directly to the right and he will be home in another two minutes" — 6 steps at S = 3 squares per minute. In sample 2 the note's detour path (up and across, away from the H squares below) is exactly the route the model requires, and the bottleneck arithmetic of the model reproduces both answers (1 and 2) exactly. A second page variant with 5x5 samples does not fit this reading and is treated as corrupted.

## Samples

Input:

```
7 3
TTTTTTT
TGGGGGT
TGGGGGT
MGGGGGD
TGGGGGT
TGGGGGT
THHHHHT
```

Output: `1`

The second sample is identical except the last row is `TGHHGGT`; output: `2`.

Constraints: 1 <= N <= 800; 1 <= S <= 10^9.

## Answer

See `solution.py`. With bh(x) the bees' arrival minute at x (BFS from all H squares), a wait of W is feasible iff there is a route on which every square x (except D) is entered at step k with k + S*W <= S*bh(x), and W <= bh(M). A BFS that only steps onto squares satisfying that deadline decides feasibility for a fixed W, feasibility is monotone in W, and binary search yields the maximum. Verified on both samples and against an independent feasibility search on hundreds of random forests (including cases where the shortest route is a trap and a detour is required).

---
Statement summary based on the HKOI Judge task page. Copyright IOI organizer. Task used under fair use as a license was not specified.
