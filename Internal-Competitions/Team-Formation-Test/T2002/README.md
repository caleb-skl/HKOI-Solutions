# T2002 Gradient Patterns

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T2002). Standard stdin/stdout task with a special judge; scoring per test case is 100% when the number of swaps C satisfies C ≤ ⌊N(N−1)/4⌋ (with lower tiers below the hard cap N(N−1)/2 + ⌊(N−1)/2⌋). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given a permutation A of 1..N (N ≤ 300) and K (1 ≤ K ≤ ⌈N/2⌉), output a sequence of adjacent swaps (button i swaps A_i and A_{i+1}) after which A has exactly K peaks — a peak being an element strictly greater than each existing neighbour (endpoints have one neighbour).

## Answer

Build one explicit target permutation: positions 1, 3, 5, …, 2K−1 receive the K largest values, and every other position receives the remaining values in decreasing order. Every peak position then exceeds its neighbours (they all hold smaller values), and no other position can be a peak because each has a larger peak neighbour or sits in a monotone filler run — so the target has exactly K peaks.

The swap distance from A to a target T is the inversion count of T read in A's position order, and reversing T complements that count: d(A, T) + d(A, reverse(T)) = N(N−1)/2 exactly, since each pair of values is inverted in exactly one of the two readings. Peak count is invariant under reversal, so both targets are valid and the nearer one is always within ⌊N(N−1)/4⌋ swaps — the 100% tier. The solution computes both distances, picks the nearer target, and emits the swaps of a bubble-into-place realisation.

Validation: exhaustive over all permutations for N ≤ 7 and every valid K (22,743 cases) — the final array always has exactly K peaks and C ≤ ⌊N(N−1)/4⌋. Nothing was submitted to the judge; solutions are written and tested locally only.
