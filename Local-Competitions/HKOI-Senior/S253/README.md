# S253 — Miles Away

Source: HKOI (Senior), Local Competitions — https://judge.hkoi.org/task/S253 (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A day is a cycle of N blocks. Alice's MA events are fixed in Byteland time; my MB events are given in local time and shift by D (mod N) per query. A K-block study session must avoid Alice's events entirely and may overlap at most T of my events (those get cancelled). For each of Q shifts D_i, decide whether such a session exists.

## Answer

Reformulate with two fixed sets on the cycle:

- **A** — the set of session starts s (Byteland) whose window [s, s + K − 1] avoids Alice's events: one interval of starts per free arc of length ≥ K.
- **g(u)** — for a start u in *local* time, the number of my events meeting [u, u + K − 1]. Event e meets the window iff u ∈ [L_e − K + 1, R_e], so g is the coverage count of those intervals — a fixed step function, computed once by a sweep. Let **G** = {u : g(u) ≤ T}.

For query D, a session at Byteland start s corresponds to local start u = s − D, so the query is feasible iff (A − D) ∩ G ≠ ∅, i.e. iff D belongs to the difference set **A − G** (mod N). Each pair (A-interval, G-interval) contributes one interval of shifts [a_lo − g_hi, a_hi − g_lo]; the union is merged once and every query is answered by binary search. K = 0 is trivially always feasible.

Complexity: the preprocessing is linearithmic except the pairwise dilation, which is O(|A| · |G|) interval pairs in the worst case (with an early exit as soon as the merged difference set covers the whole cycle).

Verified against the three samples and against brute force (all starts, all shifts) on 150 random small instances.
