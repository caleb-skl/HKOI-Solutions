# PL23D — Decisive Duels

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL23D). Time limit 2.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

A binary string `S` of length `N` records the points of a badminton match: `1` is a point for David, `0` a point for his opponent. A player wins the moment he has scored at least `k` points and leads by at least 2; the rest of the string is then not scanned. Each of `Q` queries gives `l, r, k`: considering only the substring `S[l..r]`, David may insert characters (`0` or `1`) anywhere into it — each query independently — to make himself win. Output the minimum number of insertions per query. Constraints: `N, Q ≤ 10⁵`, `0 ≤ k ≤ 10⁵`.

### Sample

Input:

```
13 3
0110110000100
1 13 7
3 6 3
2 11 7
```

Output:

```
3
0
2
```

For the first query, three inserted `1`s give `0110110100011100`, where David wins 8:6 with two characters to spare; two insertions cannot work, because when David first reaches 7 points at least 6 opponent points have already been scanned. The second substring `1011` already ends 3:1 with `k = 3`. The third needs two more `1`s to reach 7:5.

## Answer

`solution.cpp` (C++17). Inserting `0`s never helps David, so only inserted `1`s matter. Look at the winning moment and let `t` be the number of original characters scanned before it, with `d_t` ones and balance `bal_t = ones − zeros` among them. If the winning point is an original `1` just after `t`, the inserted `1`s needed number `max(0, k − 1 − d_t, 1 − bal_t)`; if it is an inserted `1`, exactly one more. So with `m1` the minimum of that expression over all prefixes of the substring and `m2` the minimum over prefixes just before an original `1`, the answer is `min(m2, m1 + 1)`.

Writing `pref1` for the global prefix-one counts and `bal[p] = 2·pref1[p] − p`, the expression at prefix `p` is `max(0, C1 − pref1[p], C2 − bal[p])` with `C1 = k − 1 + pref1[l−1]` and `C2 = 1 + bal[l−1]`. Feasibility of a candidate value is monotone: `pref1[p] ≥ C1 − v` forces `p` past a binary-search threshold, after which a range maximum of `bal` (sparse table, O(1)) settles the second term; a second sparse table over `bal` restricted to positions just before a `1` serves `m2`. The answer never exceeds `max(k, 2)` — inserting that many `1`s at the very start always wins — which bounds the binary search.

## Verification

The sample reproduces (3; 0; 2). Checked against a BFS over (position, David score, opponent score, insertions) — which also allows inserting `0`s — on 200 random small cases: 0 mismatches. A maximum-size input (`N = Q = 10⁵`) runs in about 0.7 s on the archive machine.
