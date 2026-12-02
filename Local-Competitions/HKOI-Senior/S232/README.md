# S232 — Team Formation

Source: HKOI (Senior), Local Competitions — https://judge.hkoi.org/task/S232 (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given a graph of N students (N ≤ 50000) with M enemy pairs (M ≤ 500000), partition the students into K teams so that the total number of enemy pairs placed in the same team is at most M/K. Such a partition is guaranteed to exist; output any one (K lines, empty teams allowed).

## Answer

Derandomise the uniform random assignment, whose expected number of intra-team pairs is exactly M/K. Place the students one at a time, maintaining Φ, the expected final count if the remaining students were placed uniformly at random. When student v is placed, Φ changes by e_t − d/K, where d is the number of v's already-placed enemies and e_t the number of those in the chosen team t. Since the e_t over all teams sum to d, some team has e_t ≤ d/K; placing v there never increases Φ. Starting from Φ = M/K, the finished assignment therefore has at most M/K intra-team enemy pairs.

The greedy choice needs, per student, the counts of placed enemies per team, obtained by scanning the student's adjacency list with a timestamped counter array — O(N + M) overall.

Verified on the samples and on 200 random graphs (partition validity and the bound checked exactly), plus a maximum-size instance (N = 50000, M = 500000) which runs in about 0.2 s.
