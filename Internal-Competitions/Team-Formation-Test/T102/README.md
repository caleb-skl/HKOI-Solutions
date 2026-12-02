# T102 Crossing Bridges at Night

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T102). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N ≤ 100 islands are joined by M ≤ 2000 bidirectional bridges with crossing times T_i ≤ 10^7. A traveller going from island 1 to island N is frightened after each crossing and will only cross a bridge whose time is less than or equal to the one just crossed. Find the minimum total travel time (a valid route always exists). Time limit 1 s, memory 256 MB.

Sample: the optimum is 8 + 7 + 6 = 21 via islands 1–2–3–5.

## Answer

Dijkstra over directed-edge states: dist[e] is the shortest total of a valid route from island 1 whose last bridge is e. From a state (u, v, w) the route may continue with any bridge (v, x, w′) with w′ ≤ w; the first bridge is unconstrained. The answer is the distance of the first state ending at island N extracted from the priority queue.

Validation: the sample reproduces, and 56 random small graphs match an independently implemented Dijkstra over the same state space in Python. Nothing was submitted to the judge; solutions are written and tested locally only.
