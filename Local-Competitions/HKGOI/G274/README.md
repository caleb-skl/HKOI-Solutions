# G274 — Stack or Queue?

Source: HKGOI, Local Competitions (https://judge.hkoi.org/task/G274). Time limit 2.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Carts A (N books) and B (M books) are each in Stack or Queue mode. One SWAP pops A and pushes the book into B, then pops B and pushes that book into A. Find the smallest positive number of SWAPs after which both carts' recorded sequences return to their initial states (N, M ≤ 10⁵).

## Answer

`solution.cpp` (C++20). One SWAP permutes the book slots in a single cycle (plus fixed slots), by mode pair: Stack/Stack is the identity (answer 1); Queue/Stack leaves B unchanged and rotates A (cycle = A's slots in travel order A_1, A_N, A_{N−1}, …, A_2); Stack/Queue fixes A_1..A_{N−1} and cycles A_N, B_M, …, B_1 (length M+1); Queue/Queue is one cycle through all N+M slots in travel order A_1, B_M, …, B_1, A_N, …, A_2. After t SWAPs each cycle's books have rotated by t, so the sequences return iff the value sequence around the cycle is invariant under rotation by t — the answer is its minimal period, computed with the KMP prefix function in O(N+M).

## Verification

All four samples reproduced (1, 5, 3, 3). 250 random small carts across all four mode pairs match an explicit deque simulation of the SWAP operation.
