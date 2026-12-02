# NP1803 擺渡車 (Shuttle Bus)

Source: CSP-JS-and-NOIP group, NP1803. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1803 — file I/O: `bus.in` / `bus.out`. Limits: 2 s, 256 MB.

## Problem

$n$ students arrive at a stop at times $t_i$. One shuttle bus of unlimited capacity makes a round trip in $m$ minutes and may depart again immediately on return. Departure times may be chosen freely. Minimise the total waiting time $\sum (\text{boarding time} - t_i)$. ($n \le 500$, $m \le 100$, $0 \le t_i \le 4\times10^6$.)

Samples: → 0 and → 4. A third sample is download-only on the problem page (`bus/bus3.in`).

## Answer

DP over departure times. Let $PC$/$PS$ be the prefix counts and time-sums of arrivals, and let $g[t]$ be the minimum total waiting of all students arriving by time $t$, given a bus departs at $t$. The previous departure $t' \le t - m$ hands over the students arriving in $(t', t]$, who wait $(PC(t) - PC(t'))\cdot t - (PS(t) - PS(t'))$ in total; the first departure has no predecessor. So

$$g[t] = PC(t)\cdot t - PS(t) + \min\Big(0,\ \min_{t' \le t-m} \big(g[t'] + PS(t') - PC(t')\cdot t\big)\Big),$$

and the answer is $\min_{t \ge \max t_i} g[t]$ over $t \le \max t_i + m$ (the last bus never needs to leave later). The inner minimum is over lines of slope $-PC(t')$ and intercept $g[t'] + PS(t')$, added in non-increasing slope order and queried at increasing $t$ — a monotone convex hull trick, $O(\max t_i)$ overall.

Verification: the C++ matches an $O(T^2)$ implementation of the same recurrence on random medium cases, and both match an exhaustive enumeration of departure-time subsets on 60 tiny cases; the samples reproduce.
