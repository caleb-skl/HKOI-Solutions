# NP1802 龍虎鬥 (Dragon–Tiger Fight)

Source: CSP-JS-and-NOIP group, NP1802. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1802 — file I/O: `fight.in` / `fight.out`. Limits: 1 s, 256 MB.

## Problem

$n$ camps in a line; camp $i$ holds $c_i$ workers. Camp $m$ is the boundary: camps to its left belong to Dragon, to its right to Tiger, and camp $m$ itself to neither. A camp's momentum is its worker count times its distance from $m$; a side's momentum is the sum over its camps. First $s_1$ extra workers appear at camp $p_1$. Then all $s_2$ workers in hand must be sent to a single camp $p_2$ (taking that camp's allegiance, or neither at camp $m$) so as to minimise the absolute difference between the two sides' momenta; ties take the smallest $p_2$. Print $p_2$. ($n \le 10^5$; $c_i, s_1, s_2 \le 10^9$.)

Samples: → 2 and → 1.

## Answer

Compute both momentums once (128-bit accumulation: the sums can approach $5\times10^{18}$), then try every $p_2$: placing at $p < m$ adds $s_2 (m - p)$ to Dragon, at $p > m$ adds $s_2 (p - m)$ to Tiger, at $p = m$ adds nothing. Keep the first (smallest) minimiser.

Verification: both samples reproduce; the research pass independently enumerated all placements for both samples and found the same unique optima.
