# T114 Current Flow

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T114). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

An N × M grid (N, M ≤ 1000) has a distinct air pressure per square. A particle moves each second to the adjacent square with the highest pressure, if any neighbour is higher; otherwise it stays. Given one time T (≤ 10^9) and Q ≤ 100,000 starting squares, output where each particle is at time T. Time limit 1 s, memory 64 MB.

Sample: on the 2 × 4 grid in the statement with T = 2, the particle from (2,1) is at (2,3) and the one from (1,4) is at (2,4).

## Answer

Every square points to its highest-pressure neighbour (pressures are distinct, so there are no ties), or to itself if it is a local peak. Pointers strictly increase pressure, so they form a forest of arborescences rooted at the peaks, and a particle's position at time T is its ancestor at distance min(T, depth). The children lists are built in CSR form and an iterative DFS from each root maintains the current path stack: a node at depth d has its T-ancestor at stack[d − T] (or the root when d ≤ T). This answers every square in O(1), for O(N·M + Q) total.

Validation: the sample reproduces, and 40 randomised small grids with random T match direct step-by-step simulation for every query. Nothing was submitted to the judge; solutions are written and tested locally only.
