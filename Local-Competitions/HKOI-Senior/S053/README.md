# S053 — Atlantis

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S053). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

2N objects have given heights; N are islands and N are their controllers, each controller exactly K metres below its island for a single unknown K > 0. Output any valid K and the N controller heights (a solution is guaranteed).

## Answer

`solution.cpp` (C++20). The smallest height must be a controller (nothing below it could be its island's partner), so K = h_i − h_min for some i. For a fixed K the pairing is forced greedily — the smallest remaining height is a controller whose island must be exactly K above it — which decides feasibility in O(N log N) with a multiset; candidates are also pre-filtered by the sum condition Σh = 2·Σcontrollers + N·K. The first feasible candidate is output (any valid solution is accepted; on the sample the solver finds K = 2, controllers {1, 4, 5, 8}, while the statement's sample uses K = 4).

## Verification

200 random planted instances (with duplicate heights): every output is a valid split — K > 0, the controllers form a sub-multiset, and adding K to each gives exactly the complementary heights.
