# PC2412 Code Crazy

Source: CityU-HKSC group, PC2412. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2412 — standard I/O. Limits: 1 s, 256 MB.

## Problem

Tommy needs $\sum_i C[i]$ dollars in total. A mission takes at least $T$ seconds, but he may wait at the finish line to record any slower time. The first completion earns $K$ dollars; each later completion earns double the previous award if it finishes at least 1 second faster than his previous best time, and nothing otherwise. Find the minimum total time to earn enough.

Samples: $K = 1$, $T = 3$, costs $2 + 1$ → 7 (attempts of 4 s and 3 s earn 1 + 2). $K = 4$, $T = 10$, costs $6 + 20 + 1 = 27$ → 33.

## Answer

Only the total cost $S$ matters. A chain of $m$ successful attempts earns $K + 2K + \dots + 2^{m-1}K = K(2^m - 1)$, and since the finishing times are integers $\ge T$ in strictly decreasing order, their total is at least $T + (T+1) + \dots + (T+m-1) = mT + m(m-1)/2$ — achieved by finishing in $T+m-1, T+m-2, \dots, T$ seconds. Failed attempts only waste time. So take the smallest $m$ with $K(2^m - 1) \ge S$ and output $mT + m(m-1)/2$.

Verification: both samples reproduce; 25 random small instances match a Dijkstra search over attempt-by-attempt states (best time, next award, earnings).
