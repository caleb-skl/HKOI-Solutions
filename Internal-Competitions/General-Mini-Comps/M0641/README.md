# M0641 Air Tickets

Source: [HKOI Online Judge — M0641](https://judge.hkoi.org/task/M0641) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

There are T ≤ 40 ticket types and S ≤ 100 cities. Each ticket type has a price (≤ $10,000) and an ordered route of 2–10 cities. You hold at most one ticket at a time; buying a new one discards the old. A ticket must be used in order from its first city, but you may stop part-way and discard the rest; passing through a city counts as visiting it. Given an itinerary of 2–10 cities to visit in order (the trip is guaranteed possible), minimise the total cost. Print the minimum cost, then the numbers of the tickets used, in order. Any optimal sequence is accepted (special judge).

Samples: tickets (150: 1-3-2), (100: 1-2), (100: 2-3), itinerary 1-2-3 → cost `200`, tickets `2 3`; tickets (100: 3-4), (100: 1-4-3), (200: 1-2-3), itinerary 1-2-3-4 → cost `300`, tickets `3 1`.

## Answer

[solution.cpp](solution.cpp). Dijkstra over states (current city, number of itinerary cities visited) — at most 100 × 10 states. From a state, each ticket whose route starts at the current city is ridden step by step; every leg endpoint is a reachable next state (stop there, pay the price), with the visited count advanced whenever the route passes the next itinerary city. Parent pointers reconstruct one optimal ticket sequence. Verified on 80 random feasible instances: the cost matches an independently implemented Dijkstra, and the emitted sequence was simulated stop-by-stop to confirm it completes the itinerary at exactly that cost. Both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
