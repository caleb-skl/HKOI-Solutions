# PL23E — Enthusiast of Algorithms

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL23E). Time limit 2.000 s, memory 256 MB. Standard input/output. (The problem statement is © 2023 by the HKOI Organizing Committee.)

## Problem

There are `N` categories of algorithms; category `i` contains `a_i` algorithms. Bob has `K` days and learns exactly `M` algorithms every day, all from a single category on each day. He learns a category's algorithms in order, may use a category on several days, may leave a category unfinished, but once he stops learning from a category he cannot return to it. Find the largest positive integer `M` for which `K` days can be filled this way. Constraints: `1 ≤ N, K ≤ 10⁵`, `1 ≤ a_i ≤ 10⁹`, `Σ a_i ≥ K`. There are no subtasks.

### Sample

Input:

```
5 5
4 6 7 3 1
```

Output: `3` — one day from category 1, two from category 2, two from category 3; `M = 4` yields only `1 + 1 + 1 + 0 + 0 = 3` days.

## Answer

`solution.cpp` (C++17). Category `i` can supply exactly `⌊a_i / M⌋` full days of size `M` (the leftover algorithms are simply never learned, and the no-return rule is satisfied by taking a category's days consecutively), so `M` is feasible iff `Σ_i ⌊a_i / M⌋ ≥ K`. The predicate is monotone decreasing in `M`, so binary search the largest feasible `M` in `[1, max a_i]`; `M = 1` is always feasible since `Σ a_i ≥ K`. The feasibility sum is accumulated in `__int128` with early exit once it reaches `K`.

## Verification

The sample reproduces (3). Checked against a linear scan over all `M` on 200 random small cases — 0 mismatches.
