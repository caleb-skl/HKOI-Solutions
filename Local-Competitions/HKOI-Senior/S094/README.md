# S094 — Reaching the Destination

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S094). Time limit 1.000 s, memory 64 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On a board 0..N, starting at 0, follow the predicted rolls A_P, A_{P+1}, …, A_M (values 0, 1, 2) from a chosen start P, bouncing at N (i+k > N moves to 2N−i−k). Choose the start that finishes (lands exactly on N) in the fewest rounds; ties go to the earliest start. Output P and Q, or "Impossible".

## Answer

`solution.cpp` (C++20). The position never decreases: with i ≤ N−1 and k ≤ 2 the bounce fires only at i = N−1, k = 2, and stays at N−1. So from P, the first index where the partial sum of rolls reaches ≥ N−1 decides everything — sum exactly N finishes there; sum exactly N−1 finishes at the next roll equal to 1. Two pointers over the prefix sums plus a scan of the 1-positions evaluate every P in O(M) total.

## Verification

The sample gives "2 3". 300 random small cases match brute-force simulation of every start.
