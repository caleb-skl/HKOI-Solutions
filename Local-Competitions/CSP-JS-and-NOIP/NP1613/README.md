# NP1613 換教室 (Changing Classrooms)

Source: CSP-JS-and-NOIP group, NP1613. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1613 — file I/O: `classroom.in` / `classroom.out`. Limits: 1 s, 512 MB.

## Problem

There are $n \le 2000$ periods; in period $i$ the student is assigned room $c_i$, while the same lesson is also held in room $d_i$. Before the term he may apply to switch the room for at most $m \le 2000$ periods, choosing the set up front; the application for period $i$ succeeds independently with probability $k_i$, and then he attends $d_i$ instead of $c_i$. Moving between consecutive periods costs the shortest-path distance in a connected undirected graph of $v \le 300$ rooms with edge weights at most 100. Output the minimum possible expected total travel cost, rounded to two decimals (the data guarantee a $4 \times 10^{-3}$ tolerance).

Sample: answer 2.80, with the explanation enumerating all seven application sets and their expectations.

## Answer

All-pairs shortest paths by Floyd–Warshall ($v \le 300$). Then DP over periods with two arrays: $dp_0[j]$ / $dp_1[j]$ = minimum expected cost up to the previous period using $j$ applications, with the previous period not applied / applied. Extending to the current period adds the expected leg cost: each endpoint contributes its assigned room with probability 1 if its period was not applied, or mixes the two rooms with probabilities $1 - k$ and $k$ if it was. The answer is the minimum over $j \le m$ after the last period. Complexity $O(n m)$ after the Floyd–Warshall.

Verification: the sample reproduces (2.80, agreeing with the explanation's full enumeration); 120 random small instances matched an exact rational brute force that enumerates every application set and every outcome.
