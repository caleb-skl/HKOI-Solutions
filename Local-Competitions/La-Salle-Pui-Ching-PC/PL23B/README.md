# PL23B — Binary Bracket

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL23B). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

A single-elimination tournament has `2^K` players (`1 ≤ K ≤ 18`) with power indices `P_i`. Round 1 pairs players (1, 2), (3, 4), …; winners are paired in the same order in later rounds, for `2^K − 1` matches in total. Any player may win any match. A match is an **upset** if `P_winner < P_loser − X` for a given constant `X`. For each player, output the minimum possible total number of upsets in the whole tournament, over all possible results, subject to that player becoming champion.

### Samples

Input:

```
2 1
1 3 2 4
```

Output: `2 0 1 0`.

Input:

```
3 2
4 3 1 6 2 1 6 5
```

Output: `0 1 2 0 1 2 0 0`.

## Answer

`solution.cpp` (C++17). For a bracket segment `S` and player `w ∈ S`, let `cost_S(w)` be the minimum upsets inside `S` when `w` wins `S`. When two halves `L, R` merge, a winner `w` of `L` additionally pays `cost_L(w) + min over opponents u ∈ R of (cost_R(u) + [P_w < P_u − X])`. That inner minimum splits at `P_u ≤ P_w + X` (no upset) versus `P_u > P_w + X` (one upset), so each segment keeps its players sorted by power with prefix and suffix minima of `cost`; because winners are queried in ascending power order, the split point advances monotonically (two pointers). Merging level by level up to the root yields every player's answer in `O(N)` work per level, `N = 2^K`, using flat double-buffered arrays.

## Verification

Both samples reproduce exactly. Checked against a direct `O(s²)`-per-segment merge on 300 random brackets (`K ≤ 4`) — 0 mismatches. A maximum-size bracket (`K = 18`) runs in about 0.23 s on the archive machine.
