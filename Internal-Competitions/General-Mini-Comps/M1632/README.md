# M1632 RB the Villager

Source: [HKOI Online Judge — M1632](https://judge.hkoi.org/task/M1632) · Standard I/O.

## Problem

There are N villages (2 ≤ N ≤ 10^5) joined by M trains (M ≤ 3×10^5, no multiple edges); train i joins a_i and b_i and takes c_i minutes (1 ≤ c_i ≤ L ≤ 10^9). For each village v = 2..N, find the minimum number of diamonds RB needs to travel from village 1 to v, output on separate lines.

**Cost rule.** A trip may cover any number of consecutive trains as long as its total duration does not exceed L minutes; each trip costs 1 diamond. (The judge page served a garbled statement in an earlier session — "a ride longer than L costs one diamond, otherwise free" — which contradicts every sample; the confirmed page states the per-trip rule above, exactly matching all four samples. In particular 50 + 50 = 100 ≤ L merges into one trip (sample 3, village 4 = 1) while 60 + 50 = 110 > L does not (sample 4, village 4 = 2).)

## Answer

[solution.cpp](solution.cpp). Dijkstra's algorithm over lexicographic labels (trips started, length of the current open trip). From state (s, d) an edge of length c leads to (s, d + c) if d + c ≤ L, and to (s + 1, c) otherwise — or (s + 1, closed) if c > L by itself. "No open trip" (the start, or just after such a long train) behaves exactly like a full trip of length L and is stored as L. The transitions are monotone in the label order, so the label-setting Dijkstra is exact.

Validated against exhaustive path enumeration (with optimal per-path trip segmentation) on random small graphs (0 mismatches), and all four samples reproduce: `1`, `1 / 2`, `1 / 1 / 1`, `1 / 1 / 2` (one value per line).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
