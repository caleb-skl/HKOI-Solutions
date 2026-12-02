# PL23F — Far-reaching Citations

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL23F). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

There are `N` earlier papers. Paper `i` is either independent, `s_i = u_i`, or directly extends paper `j`, `s_i = s_j ∥ u_i`, where `u_i` is a non-empty lowercase string. Rebecca's own paper is the string `t`. For each index pair `(i, j)` of `t` (equal substrings at different positions counted separately) and each paper `s_k`, if the substring `t[i..j]` occurs `x` times in `s_k` (occurrences counted with multiplicity), `x` citations to paper `k` are required. Output the total number of citations; the statement hints it fits in an unsigned long long. Constraints: `1 ≤ N ≤ 10⁵`, `1 ≤ |t| ≤ 10⁵`, total length of all `u_i` at most `10⁵`. There are no subtasks.

### Samples

Sample 1 input:

```
3
0 b
1 c
0 dc
bcdc
```

Output: `9`. Here `s_1 = b`, `s_2 = bc`, `s_3 = dc`, `t = bcdc`: `b` contributes 2, the two `c` positions 2 each, `d` 1, `bc` 1, `dc` 1. (The judge page's text extraction garbles this sample's input into `0 bcdc / 1 bc / 1 dc`, which does *not* reproduce 9; the rendered page's version above does, and governs.)

Sample 2 input:

```
5
0 ab
1 bc
1 bcd
1 cde
0 abc
abcde
```

Output: `39`. Note papers 3 and 4 extend paper 1 (`j = 1`), not the preceding paper: `s = ab, abbc, abbcd, abcde, abc`, contributing `3 + 6 + 9 + 15 + 6`.

## Answer

`solution.cpp` (C++17). Expand every `u_i` into single characters: this gives a tree `𝒯` of at most `10⁵` nodes where each node `q` stands for a prefix string `str(q)`, and the papers having `str(q)` as a prefix are exactly those ending in `q`'s subtree. For a pattern `p`, occurrences of `p` in a paper are counted by the prefix positions where `p` ends, so the total over all papers is `Σ_q paperSubCount(q) · [p is a suffix of str(q)]`. Summing over all index pairs of `t` gives `answer = Σ_q paperSubCount(q) · Gend(q)`, where `Gend(q) = Σ` over all suffixes `w` of `str(q)` of `occ_t(w)` and `occ_t(w)` counts occurrences of `w` in `t`.

All `Gend` values come from the suffix automaton (SAM) of `t`. With `occ(state)` the endpos count and `upSum(x) = Σ` over suffix-link ancestors `u` of `x` (including `x`) of `occ(u)·(len(u) − len(link(u)))`, scanning `str(q)` through the SAM yields the longest suffix of `str(q)` occurring in `t`, with state `v` and length `L`, and then `Gend(q) = upSum(link(v)) + occ(v)·(L − len(link(v)))` — the suffixes of `str(q)` that occur in `t` are exactly the suffixes of that longest one, partitioned by SAM state along the suffix-link chain. Completed SAM transitions with precomputed fallback lengths (for a state without a direct transition on `c`, the fallback target and resulting length are inherited from its suffix link) make each tree edge `O(1)`; parent ids in `𝒯` are always smaller than child ids, so one pass in id order computes every node's `(v, L)`, and a reverse pass accumulates the subtree paper counts. The total is accumulated in `unsigned __int128`.

## Verification

Both samples reproduce (9; 39). Checked against direct string construction and occurrence counting on 80 random small cases (alphabet `{a,b,c}`, chained and branching extensions) — 0 mismatches. Stress cases run well inside the limit on the archive machine: a chain of `10⁵` papers each appending `a` with `t = a^100000` (answer `12500416670416675000`, matching the closed form `½ Σ_m (m³ + m²)`) in about 0.08 s, and random papers with a random `|t| = 10⁵` in about 0.16 s.
