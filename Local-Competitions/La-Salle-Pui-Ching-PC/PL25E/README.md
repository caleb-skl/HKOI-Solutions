# PL25E Express Trains

Source: La-Salle-Pui-Ching-PC group, PL25E. (The problem statement is © the organiser, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PL25E — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

$N$ stations in a line, station $i$ has level $A_i \in [1, M]$. A train of type $j$ stops exactly at the stations with $A_i \le j$, in increasing order; riding between two consecutive stops of any train takes 1 minute, transfers are free, and trains travel only forward. For each of $Q$ trips $(U_i, V_i)$ with $U_i < V_i$ ($N, Q \le 10^5$), output the minimum travel time.

Sample: $A = (3,4,1,2,4,2,4,3,1)$; trips (2,7), (3,8), (1,9), (2,8), (2,5) → 4, 3, 2, 4, 3.

## Answer

A single ride can take you from $i$ to $k > i$ iff $\max(A_i, A_k)$ is strictly smaller than every $A$ strictly between them (take a train of type $\max(A_i, A_k)$: both stations are stops, and no station between them is). Two natural greedy rules fail: jumping to the farthest reachable station can overshoot the target (with $A = (1,2,2,1)$, station 1 reaches station 4 in one ride but station 3 only in two), and a flat "+2 correction" fails on plateaus of equal levels ($A = (1,2,2,2,1)$, 1 → 4 takes 3 rides). The rule that works is: always ride to the farthest reachable station that does not pass the target.

Counting those greedy rides has a closed form. Let $w$ be the first position of the minimum of $A$ on $[U, V]$. No ride crosses $w$ (its level is a strict barrier), so the trip splits: $\text{ans}(U, V) = D_2(U, w) + D_1(w, V)$, where, writing $\text{nextLess}[z]$ / $\text{prevLess}[z]$ for the nearest index to the right / left of $z$ with a strictly smaller $A$ value,

$$D_1(w, V) = \#\{z \in (w, V] : \text{nextLess}[z] > V\}, \qquad D_2(U, w) = \#\{z \in [U, w) : \text{prevLess}[z] < U\}.$$

(On each side of $w$ the endpoint is the interval minimum, and the greedy rides land exactly on the successive first-argmin positions, which are precisely the indices counted above.) Both counts are offline sweeps with a Fenwick tree after monotonic-stack computation of nextLess/prevLess; $w$ is a first-argmin RMQ answered by a sparse table. $O((N + Q) \log N)$ overall.

Verification: the closed form matched BFS on the exact ride graph for all 243,576 (array, query) cases over alphabets $\{1,2,3\}$ up to length 8 and 18,000 random larger cases; the filed program additionally matched BFS on 4,800 random queries ($N \le 60$), and reproduces the sample.
