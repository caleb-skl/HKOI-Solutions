# PL18E — Error

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL18E). Time limit 2.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Numbers are added one at a time to a sum that starts at 0; after each addition the sum must lie in [0, 99999999]. Given N ≤ 10 integers a_i with |a_i| ≤ 99999999, decide whether there is an order of adding all of them that never leaves the range. Output OK or Error.

Samples: (33334444, -10000000, -20000000, 87654321) → OK; (-1, -2, -3) → Error; (10000, -3000, -2600) → OK.

## Answer

`solution.cpp` (C++17). The sum after adding any subset is the same regardless of order, so feasibility is a path problem over subsets: reachable[mask] holds iff some element i ∈ mask can be added last, i.e. reachable[mask ∖ {i}] and sum(mask) ∈ [0, 99999999]. Answer from reachable[full set]. O(2^N · N).

## Verification

All three samples reproduce. 300 random instances (N ≤ 8) against brute force over all permutations: 0 mismatches.
