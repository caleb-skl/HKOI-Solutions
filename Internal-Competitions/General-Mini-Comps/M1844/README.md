# M1844 Spiderman and Lamp Posts

Source: [HKOI Online Judge — M1844](https://judge.hkoi.org/task/M1844) · Standard I/O, 1.000 s, 256 MB.

## Problem

N lamp posts stand at x = 0..N−1 with heights h_i (ΣN ≤ 10^6 over test cases, h_i ≤ 10^9). Spiderman starts on top of post 1 and wants the top of post N. A swing attaches the rope to a post j ahead at height H_2 ≤ h_j; with rope length L equal to the distance from his current top (i−1, h_i) to the attachment point, he swings along the circular arc to the mirror point (2j−i−1, h_i). The swing is complete only if the arc touches neither the ground nor any other lamp post; he can continue only if a post stands at the landing point with its top exactly there. Find the minimum number of swings, or −1.

## Samples

```
3 / 1 1 1 -> 1
2 / 1 1 -> -1
3 / 2 1 2 -> -1
```

## Answer

[solution.cpp](solution.cpp) — A swing i → i′ forces i′ = 2j − i and h_{i′} = h_i =: H. Every feasibility condition is a lower bound on H_2 (the arc's height over any intermediate post increases with H_2, as does the ground clearance), so attach at the top, H_2 = h_j. With d = j − i and L² = d² + (H − h_j)², the swing is feasible iff:

- every intermediate post k ≠ j has h_k < H (the arc sags below H between its endpoints) and h_k < h_j;
- ground: L ≤ h_j, i.e. d² + H² ≤ 2H·h_j (equality is allowed: the arc's lowest point is directly below the attachment post, and Sample 1 has L = h_j = 1 and succeeds);
- clearance: (k−j)² + (h_k − h_j)² > L² for every intermediate k ≠ j — the circle around the attachment point must not reach any intermediate post's top.

Candidate landing pairs are O(N): for each height value only consecutive occurrences can pair, plus a skip-one pair whose middle occurrence is exactly the centre (any wider pair contains a same-height intermediate that is not the attachment post and blocks the swing). Conditions are checked with a sparse-table range maximum and an outward scan from j that stops once (k−j)² > L²; edges go from lower to higher indices, so one forward pass yields the minimum number of swings. Verified against the samples and an all-pairs reference implementation on 400 random small instances.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
