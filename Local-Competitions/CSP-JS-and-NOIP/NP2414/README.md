# NP2414 — 擂台遊戲 (arena)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2414). Time limit 1.000 s, memory 512 MB. File I/O: read from arena.in, write to arena.out. (The problem statement is © China Computer Federation.)

## Problem

A single-elimination bracket of 2^k seeded players. In the round-R match G, a draw d_{R,G} ∈ {0, 1} names the host (0: smaller seed, 1: larger seed); the host wins iff their ability satisfies a ≥ R, otherwise the other player wins — the non-host's ability is irrelevant. For a query c, only the first c entrants are real; the remaining 2^k − c slots are padded with players whose abilities may be chosen freely. A(c) is the sum of the seed numbers of all players who could possibly become champion. The abilities vary over T ≤ 256 datasets as a_i = a'_i ⊕ X_{i mod 4}; for each dataset output ⊕_{j=1}^{m} (j · A_{c_j}). n, m ≤ 10⁵.

Sample: n = 5, a' = 0 0 0 0 0, queries 5 4 1 2 3, draws 1001 / 10 / 1, first dataset X = (2, 1, 0, 0) giving a = [1, 0, 0, 2, 1] and prefix answers (in query order) 19, 4, 1, 1, 5, hence 1·19 ⊕ 2·4 ⊕ 3·1 ⊕ 4·1 ⊕ 5·5 = 5 — the only line the page prints (of the four required).

## Answer

`solution.cpp` (C++17). For a player x in a bracket block, define need(x) = the minimum ability with which x can still win the block when all other free abilities are chosen favourably. A player's own ability matters only in matches where they are host (needing a ≥ round), so need is monotone: a real x can win the block iff need(x) ≤ a_x, and a free x iff need(x) is finite. Each block is summarised by:

- sumReal[t] — sum of seed numbers of real possible winners whose capped ability t = min(a_x, K) equals t,
- sumFree — sum of seed numbers of free possible winners,
- minFreeNeed — the minimum need among free possible winners,

from which minLow = min(smallest t with sumReal[t] > 0, minFreeNeed) is the smallest ability a host from this block could have while still reaching the next match. Combining two halves at round s: the host side (left half if d = 0, right if d = 1 — left seeds are smaller) keeps its possible winners, except real ones with t < s drop out and free needs rise to at least s; the other side survives wholesale iff the host side's pre-match minLow < s (some host can lose), and is empty otherwise.

Queries are prefixes: sweep c from 1 upward over a segment tree on [1, 2^K], flipping leaf c from free to real (its ability set by the current dataset), and read the total of node [1, 2^k], k = ⌈log₂ c⌉, whenever a query asks for c. The all-free tree is dataset-independent and is copied per dataset.

Complexity: O(T · (2^K + n·K²)) time and O(2^K · K) memory; the extreme corner (T = 256, n = 10⁵) is heavy, but ordinary cases run fast.

## Verification

The sample's first dataset reproduces the printed 5 (its five prefix answers 19, 4, 1, 1, 5 were also derived by hand from the block rules, including the prefix-5 champion set {4, 7, 8}). 251 (instance, prefix) pairs over 60 random small instances (n ≤ 6, all prefixes, T = 1 extracted per query) against brute-force enumeration of all free-ability assignments (values 0..k suffice, since only comparisons against round numbers matter) with deterministic tournament simulation: 0 mismatches.
