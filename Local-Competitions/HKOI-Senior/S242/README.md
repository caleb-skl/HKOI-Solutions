# S242 — Path of Infinity

Source: HKOI (Senior), Local Competitions — https://judge.hkoi.org/task/S242 (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Two circular railway lines share exactly one station: stations 1..N form one cycle, stations N..2N−1 form the other, station N is shared (2N − 1 stations in total). Passing through station i costs C_i dollars each time (the starting station counts, revisits count). If a journey's total is negative the passenger is charged 0. For Q scenarios (X_j → Y_j), find the minimum amount charged.

## Answer

A journey is a walk; its cost is the sum of C over visited stations with multiplicity. Any walk is a simple path plus inserted closed walks, so the answer is governed by the cheapest closed walks. A closed walk decomposes into full loops of either circle and go-and-return traversals of single edges, so a negative closed walk exists iff Σ_{1..N} C_i < 0, or Σ_{N..2N−1} C_i < 0, or C_u + C_v < 0 for some edge (u, v). In that case the loop can be repeated to push any journey's total below 0, and every answer is 0.

Otherwise every closed walk costs ≥ 0, so an optimal journey is a simple path, and the answer is max(0, shortest path cost). On one cycle the shortest path between two stations is the cheaper of the two arcs (inclusive station sums, from prefix sums). Stations on different cycles must pass through the shared station N: d(X, Y) = d_A(X, N) + d_B(N, Y) − C_N. Each query is O(1) after O(N) preprocessing.

Verified on both samples and on 400 random small instances against a Bellman–Ford ground truth with negative-cycle reachability detection.
