# M25AE A Symphony of Lights

Source: [HKOI Online Judge — M25AE](https://judge.hkoi.org/task/M25AE) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

N skyscrapers in a row (2 ≤ N ≤ 10⁵) are lit one per time step; after the first, each newly lit skyscraper must be adjacent to an already-lit one. Given X and Y, decide whether skyscraper Y can be the one lit at time X in some valid order; if so, output `Yes` and such a permutation of 1…N, else `No`.

Samples: `5 2 4` → Yes, e.g. `3 4 2 1 5`; `5 5 4` → No.

## Answer

[solution.cpp](solution.cpp). The lit set is always a contiguous interval, and the skyscraper lit at time X is an endpoint of the size-X interval lit at that moment. So Y must be an endpoint of an interval of length X containing it: Y is the right endpoint iff X ≤ Y (interval [Y−X+1, Y]), or the left endpoint iff Y+X−1 ≤ N (interval [Y, Y+X−1]); feasible iff either holds. Construction for the right-endpoint case: light Y−X+1, …, Y in increasing order (Y lands exactly at time X), then the remaining left side in decreasing order, then the right side in increasing order; the left-endpoint case is symmetric. Verified against exhaustive enumeration of all interval-growth orderings for every (N, X, Y) with N ≤ 8, including validation of the emitted permutations.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
