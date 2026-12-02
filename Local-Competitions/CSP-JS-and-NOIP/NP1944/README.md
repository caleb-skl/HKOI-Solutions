# NP1944 散步 (Walk)

Source: CSP-JS-and-NOIP group, NP1944. (The problem statement is © HKOI.)
Problem page: https://judge.hkoi.org/task/NP1944 — file I/O: `walk.in` / `walk.out`. Limits: 1 s, 256 MB. The page notes unofficial test data.

## Problem

A circular track of length $L$ has $m$ exits (exit 1 at position 0, exit $i$ at $a_2 + \dots + a_i$); exit $i$ lets at most $l_i$ people leave. Each of $n$ people starts at a distinct position $b_i$ and walks forever at speed 1 in a fixed direction ($s_i = 0$ counter-clockwise, $1$ clockwise), leaving through the first exit they reach that still has capacity at their arrival moment; if two people arrive at an exit with one place left at the same moment, the smaller-numbered person leaves. Let $k_i$ be person $i$'s exit number, or 0 if they never leave. Print $1 k_1 \oplus 2 k_2 \oplus \dots \oplus n k_n$. ($n, m \le 10^5$.)

Samples: both give $k = [2,1,1] \to 3$ and $k = [1,2,0] \to 5$ on a 2-exit track.

## Answer

Event-driven simulation with one optimisation. Arrivals are processed in time order (ties by person number, matching the statement) from a priority queue. Naively a rejected person advances one exit at a time, which is quadratic when many people file past many full exits. Instead, when a person is rejected at an exit, they jump straight to the first exit in their direction that is not full *at that moment* (walking speed is constant and full exits stay full, so the skipped exits would certainly reject them too, and their arrival time at the target is unchanged). A Fenwick tree over the exits with remaining capacity finds the next non-full exit in either direction (with wrap-around) in $O(\log m)$; exits with $l_i = 0$ are dropped from the structure up front. A person whose target fills before they arrive is simply rejected again on arrival and jumps onward; when no exit has capacity left, everyone remaining gets $k_i = 0$.

Verification: both samples reproduce. The jumping simulation was checked against a naive one-exit-at-a-time simulation on 3,000 random small instances, and the C++ implementation against the naive simulation on 400 more, 0 mismatches.
