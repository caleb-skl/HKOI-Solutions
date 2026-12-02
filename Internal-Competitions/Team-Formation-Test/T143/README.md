# T143 Territory

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T143). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

There are n villages (n ≤ 10^5), m two-way roads (m ≤ 2·10^5) with lengths l_i ≤ 10^4, and k kingdoms whose capitals are at distinct villages c_1, …, c_k. A village belongs to kingdom j if and only if c_j is the unique closest capital to it by shortest-path distance (unreachable counts as infinity). Output each village's owner, or 0 for neutral villages (a tie for closest, or no capital reachable).

Sample: n=6, m=6, k=2, capitals 1 and 5, roads 1-2 (1), 2-3 (1), 4-2 (2), 5-3 (3), 4-5 (3), 5-6 (1) → 1 1 1 0 2 2 (village 4 is at distance 3 from both capitals).

## Answer

Run Dijkstra once with all capitals as simultaneous sources. Each village tracks its best distance, the source kingdom achieving it, and a contested flag. Relaxing an edge with a strictly smaller distance adopts the neighbour's source and flag; relaxing with an equal distance from a different source, or from a contested node, marks the village contested (and re-queues it so the flag propagates — a village whose best route passes through a contested village is itself reached equally well by two capitals). The answer is the source if the village is reachable and uncontested, else 0. Complexity O((n + m) log n).

Validation: the sample reproduces, and the algorithm matches a per-capital brute-force Dijkstra on 300 randomised small graphs (including disconnected graphs and multi-way ties). Nothing was submitted to the judge; solutions are written and tested locally only.
