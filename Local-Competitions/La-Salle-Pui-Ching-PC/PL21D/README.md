# PL21D — Double Queue

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL21D). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Dan must buy from both Alice's and Bob's shops, in either order. At time 0 there are Q_a customers at Alice's and Q_b at Bob's; Dan may join either queue immediately. Service takes S_a (resp. S_b) seconds per customer, first-come-first-served; if Dan and other customers arrive at the same time, Dan queues behind them. Walking between the shops takes W seconds. N more customers arrive at Alice's at times A_i and M more at Bob's at times B_i (both sorted). Find the minimum time to finish both purchases. (Q_a, Q_b, N, M ≤ 10⁵; A_i, B_i ≤ 10⁶.)

## Answer

`solution.cpp` (C++17). For one shop, given Dan's arrival time t, the customers ahead of him are exactly the initial queue plus everyone arriving at time ≤ t. Simulate the server through just those customers — initial queue back-to-back from time 0, then each arrival at max(server-free time, arrival) — and Dan finishes at max(that, t) + S. Evaluate both orders (first shop at t = 0, second at finish + W) and take the minimum. O(N + M).

## Verification

The sample reproduces (8). 150 random small instances against an independent second-by-second queue simulation (explicit FIFO queue, arrivals and Dan inserted in time order with the tie rule): 0 mismatches.
